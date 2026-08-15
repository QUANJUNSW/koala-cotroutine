#ifndef TASK_HPP
#define TASK_HPP

#include "task_promise.hpp"

#include <coroutine>
#include <functional>
#include <stdexcept>
#include <utility>

namespace koala::co
{
    template<typename Result,
             typename Executor,
             template<typename, typename> typename Promise>
    class TaskBase
    {
    public:
        using promise_type = Promise<Result, Executor>;

    public:
        TaskBase() = default;

        TaskBase(std::coroutine_handle<promise_type> h)
        : m_handle{h}
        {
        }

        TaskBase(const TaskBase &)            = delete;
        TaskBase &operator=(const TaskBase &) = delete;

        TaskBase(TaskBase &&other)
        : m_initialize_completed{std::exchange(other.m_initialize_completed, false)},
          m_handle{std::exchange(other.m_handle, nullptr)}
        {
        }

        // must do
        TaskBase &operator=(TaskBase &&other)
        {
            if (m_handle)
            {
                throw std::logic_error("TaskBase has already been assigned");
            }
            else
            {
                m_initialize_completed = std::exchange(other.m_initialize_completed, false);
                m_handle               = std::exchange(other.m_handle, nullptr);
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
        TaskBase &initialize_completed() & noexcept
        {
            m_initialize_completed = true;

            return *this;
        }

        TaskBase &&initialize_completed() && noexcept
        {
            m_initialize_completed = true;

            return std::move(*this);
        }

        TaskBase &finally(std::function<void()> func) &
        {
            if (m_initialize_completed)
            {
                throw std::logic_error("finally() must be called before the task is initialized");
            }
            else
            {
                m_handle.promise().set_finally(std::move(func));
            }
            return *this;
        }

        TaskBase &&finally(std::function<void()> func) &&
        {
            if (m_initialize_completed)
            {
                throw std::logic_error("finally() must be called before the task is initialized");
            }
            else
            {
                m_handle.promise().set_finally(std::move(func));
            }

            return std::move(*this);
        }

    protected:
        void self_execute()
        {
            if (!m_handle || !m_initialize_completed)
            {
                throw std::logic_error("TaskBase has not been initialized");
            }

            m_handle.promise().executor().execute(m_handle);
        }

    protected:
        template<typename SameResult, typename SameExecutor, bool IS_LEFT_REF>
        friend class TaskAwaiter;

        decltype(auto) result_or_throw() &
        {


            return m_handle.promise().result_or_throw();
        }

        decltype(auto) result_or_throw() &&
        {
            if constexpr (std::is_void_v<Result>)
            {
                return;
            }
            else
            {
                return std::move(m_handle.promise().result_or_throw());
            }
        }

    public:
        explicit operator bool() const noexcept
        {
            return m_handle && !m_handle.done();
        }

    protected:
        bool m_initialize_completed{false};
        std::coroutine_handle<promise_type> m_handle;
    };

    template<typename Result, typename Executor>
    class TopTask;

    template<typename Result, typename Executor>
    class NestedTask : public TaskBase<Result, Executor, NestedTaskPromise>
    {
    private:
        using Base = TaskBase<Result, Executor, NestedTaskPromise>;

    private:
        template<typename SameResult, typename SameExecutor, bool IS_LEFT_REF>
        friend class TaskAwaiter;

    public:
        NestedTask &finally(std::function<void()> func) &
        {
            Base::finally(std::move(func));
            return *this;
        }

        NestedTask &&finally(std::function<void()> func) &&
        {
            Base::finally(std::move(func));
            return std::move(*this);
        }
    };

    template<typename Result, typename Executor>
    class TopTask : public TaskBase<Result, Executor, TopTaskPromise>
    {
    private:
        using Base = TaskBase<Result, Executor, TopTaskPromise>;

    public:
        using Base::Base;
        using Base::result_or_throw;
        using Base::self_execute;

    public:
        TopTask &finally(std::function<void()> func) &
        {
            Base::finally(std::move(func));
            return *this;
        }

        TopTask &&finally(std::function<void()> func) &&
        {
            Base::finally(std::move(func));
            return std::move(*this);
        }

        TopTask &initialize_completed() & noexcept
        {
            Base::initialize_completed();
            return *this;
        }

        TopTask &&initialize_completed() && noexcept
        {
            Base::initialize_completed();
            return std::move(*this);
        }
    };

}// namespace koala::co


#endif// TASK_HPP