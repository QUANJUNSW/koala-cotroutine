#ifndef RESULT_HPP
#define RESULT_HPP

#include <atomic>
#include <exception>
#include <type_traits>
#include <utility>
#include <variant>

namespace koala::co
{
    // clang-format off
    template<typename T>
    concept valid_result_type = !std::is_same_v<std::remove_cvref_t<T>, std::exception_ptr> &&
    							!std::is_same_v<std::remove_cvref_t<T>, std::monostate>;
    // clang-format on


    template<valid_result_type Result>
    class ResultStorage
    {
    public:
        template<typename U>
        void return_value(U &&u)
        {
            m_exception_ptr.template emplace<Result>(std::forward<U>(u));
        }

        void unhandled_exception()
        {
            m_exception_ptr.template emplace<std::exception_ptr>(std::current_exception());
        }

        Result &result_or_throw()
        {
            if (std::holds_alternative<std::exception_ptr>(m_exception_ptr))
            {
                std::rethrow_exception(std::get<std::exception_ptr>(m_exception_ptr));
            }
            else
            {
                return std::get<Result>(m_exception_ptr);
            }
        }

    private:
        std::variant<std::monostate, Result, std::exception_ptr> m_exception_ptr;
    };


    // return_value and return_void could not appear in a single class,
    // so it has to use full specialization
    template<>
    class ResultStorage<void>
    {
    public:
        static void return_void() noexcept
        {
        }

        void unhandled_exception()
        {
            m_exception_ptr = std::current_exception();
        }

        void result_or_throw()
        {
            if (m_exception_ptr)
            {
                std::rethrow_exception(m_exception_ptr);
            }
        }

    private:
        std::exception_ptr m_exception_ptr;
    };


    template<typename Result>
    class BlockedResultStorageBase
    : protected ResultStorage<Result>
    {
    private:
        using Base = ResultStorage<Result>;

    public:
        void unhandled_exception()
        {
            Base::unhandled_exception();

            m_notifier.test_and_set(std::memory_order_release);
            m_notifier.notify_one();
        }

    protected:
        std::atomic_flag m_notifier;
    };

    template<typename Result>
    class BlockedResultStorage
    : public BlockedResultStorageBase<Result>
    {
    private:
        using Base = BlockedResultStorageBase<Result>;

    public:
        template<typename U>
        void return_value(U &&u)
        {
            Base::return_value(std::forward<U>(u));

            this->m_notifier.test_and_set(std::memory_order_release);
            this->m_notifier.notify_one();
        }

        Result &result_or_throw()
        {
            this->m_notifier.wait(false, std::memory_order_acquire);

            return Base::result_or_throw();
        }
    };

    template<>
    class BlockedResultStorage<void>
    : public BlockedResultStorageBase<void>
    {
    private:
        using Base = BlockedResultStorageBase<void>;

    public:
        void return_void()
        {
            Base::return_void();

            this->m_notifier.test_and_set(std::memory_order_release);
            this->m_notifier.notify_one();
        }

        void result_or_throw()
        {
            this->m_notifier.wait(false, std::memory_order_acquire);

            return Base::result_or_throw();
        }
    };

}// namespace koala::co


#endif// RESULT_HPP