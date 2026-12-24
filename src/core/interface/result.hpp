#ifndef RESULT_HPP
#define RESULT_HPP
#include <exception>
#include <type_traits>
#include <utility>
#include <variant>

namespace koala::co
{
    // clang-format off
    template<typename T>
    concept result = !std::is_same_v<std::remove_cvref_t<T>, std::exception_ptr> &&
    				 !std::is_same_v<std::remove_cvref_t<T>, std::monostate>;
    // clang-format on

    template<result Result>
    class ResultStorage
    {
    public:
        template<typename U>
        void return_value(U &&u)
        {
            m_storage.template emplace<Result>(std::forward<U>(u));
        }

        void unhandled_exception()
        {
            m_storage.template emplace<std::exception_ptr>(std::current_exception());
        }

        Result &result_or_throw()
        {
            if (std::holds_alternative<std::exception_ptr>(m_storage))
            {
                std::rethrow_exception(std::get<std::exception_ptr>(m_storage));
            }
            else
            {
                return std::get<Result>(m_storage);
            }
        }

    private:
        std::variant<std::monostate, Result, std::exception_ptr> m_storage;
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
}// namespace koala::co


#endif// RESULT_HPP