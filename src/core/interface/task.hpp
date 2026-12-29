#ifndef KOALA_COROUTINE_TASK_HPP
#define KOALA_COROUTINE_TASK_HPP

#include "core_util.hpp"
#include "task_promise.hpp"

#include <coroutine>
#include <utility>

namespace koala::co
{
    template<result Result>
    class Task
    {
    public:
        using result_type = Result;

    public:
        using promise_type = TaskPromise<result_type>;

    public:
        Task() = default;

        Task(std::coroutine_handle<promise_type> h) noexcept
        : m_handle{h}
        {
        }

        Task(const Task &)            = delete;
        Task &operator=(const Task &) = delete;

        Task(Task &&other) noexcept
        : m_handle{std::exchange(other.m_handle, nullptr)}
        {
        }

        Task &operator=(Task &&other) noexcept
        {
            m_handle = std::exchange(other.m_handle, nullptr);

            return *this;
        }

        ~Task()
        {
            if (m_handle)
            {
                m_handle.destroy();
            }
        }

    public:
        template<typename TaskStorage>
        class TaskAwaiter
        {
        public:
            TaskAwaiter(TaskStorage &&task_ref)
            : m_task{std::forward<TaskStorage>(task_ref)}
            {
            }

        public:
            static bool await_ready() noexcept
            {
                return false;
            }

            template<typename Promise>
            std::coroutine_handle<> await_suspend(std::coroutine_handle<Promise> previous_handle) noexcept
            {
                m_task.m_handle.promise().set_continuation(previous_handle);

                return m_task.m_handle;
            }

            auto &&await_resume()
            requires(!std::is_void_v<typename std::decay_t<TaskStorage>::result_type>)
            {
                return util::forward_like<TaskStorage &&>(m_task.m_handle.promise().result_or_throw());
            }

            void await_resume()
            {
                m_task.m_handle.promise().result_or_throw();
            }

        private:
            TaskStorage m_task;
        };

    public:
        friend auto operator co_await(Task &&task)
        {
            return TaskAwaiter<Task>{std::move(task)};
        }

        friend auto operator co_await(Task &task)
        {
            return TaskAwaiter<Task &>{task};
        }

    public:
        explicit operator bool() const noexcept
        {
            return m_handle;
        }

    public:
        auto release() noexcept
        {
            return std::exchange(m_handle, nullptr);
        }

    private:
        std::coroutine_handle<promise_type> m_handle;
    };
}// namespace koala::co

#endif
