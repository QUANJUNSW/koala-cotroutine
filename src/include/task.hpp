#ifndef TASK_HPP
#define TASK_HPP

#include "common_utility.hpp"
#include "task_promise.hpp"

#include <coroutine>
#include <functional>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace koala::co
{
    template<typename Result,
             typename Executor,
             template<typename, typename> typename Promise>
    class TaskBase
    {
    public:
        /// @brief cpp coroutine required
        using promise_type = Promise<Result, Executor>;

    public:
        TaskBase() = default;

        TaskBase(std::coroutine_handle<promise_type> h) noexcept
        : m_handle{h}
        {
        }

        TaskBase(const TaskBase &)            = delete;
        TaskBase &operator=(const TaskBase &) = delete;

        TaskBase(TaskBase &&other)
        : m_has_dispatched{std::exchange(other.m_has_dispatched, false)},
          m_handle{std::exchange(other.m_handle, nullptr)}
        {
        }

        TaskBase &operator=(TaskBase &&other)
        {
            if (m_handle)
            {
                throw std::logic_error("TaskBase has already been assigned");
            }
            else
            {
                m_has_dispatched = std::exchange(other.m_has_dispatched, false);
                m_handle         = std::exchange(other.m_handle, nullptr);
            }

            return *this;
        }

        ~TaskBase()
        {
            if (m_handle)
            {
                m_handle.destroy();
            }
        }

    protected:
        template<typename Self>
        auto &&finally(this Self &&self, std::function<void()> func)
        {
            if (self.m_has_dispatched)
            {
                throw std::logic_error("finally() must be called before the task has been dispatched");
            }
            else
            {
                self.m_handle.promise().append_finally(std::move(func));
            }

            return std::forward<Self>(self);
        }

    protected:
        template<typename NestedTaskRef>
        friend class NestedTaskAwaiter;

    protected:
        void dispatch_to_executor()
        {
            if (!m_handle)
            {
                throw std::logic_error{"Could not execute an empty task"};
            }

            if (m_has_dispatched)
            {
                throw std::logic_error{"Could not double execute a task"};
            }

            m_has_dispatched = true;
            m_handle.promise().executor().execute(m_handle);
        }

    protected:
        template<typename Self>
        decltype(auto) result_or_throw(this Self &&self)
        {
            if constexpr (std::is_void_v<Result>)
            {
                self.m_handle.promise().result_or_throw();
            }
            else
            {
                return util::forward_like<decltype(self)>(self.m_handle.promise().result_or_throw());
            }
        }

    public:
        explicit operator bool() const noexcept
        {
            return m_handle && !m_handle.done();
        }

    protected:
        bool m_has_dispatched{false};
        std::coroutine_handle<promise_type> m_handle;
    };

    template<typename Result, typename Executor>
    class NestedTask : public TaskBase<Result, Executor, NestedTaskPromise>
    {
    private:
        using Base = TaskBase<Result, Executor, NestedTaskPromise>;

    public:
        using Base::Base;
        using Base::finally;
    };

    template<typename Result, typename Executor>
    class TopTask : public TaskBase<Result, Executor, TopTaskPromise>
    {
    private:
        using Base = TaskBase<Result, Executor, TopTaskPromise>;

    public:
        using Base::Base;
        using Base::dispatch_to_executor;
        using Base::finally;
        using Base::result_or_throw;
    };

}// namespace koala::co


#endif// TASK_HPP