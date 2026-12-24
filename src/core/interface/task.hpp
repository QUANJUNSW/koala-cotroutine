#ifndef TASK_HPP
#define TASK_HPP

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
        template<typename T>
        requires std::is_reference_v<T>
        friend class SubTaskAwaiter;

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


    template<typename Scheduler, typename Task>
    void exec_on(Scheduler &&scheduler, Task &&task)
    {
        if constexpr (requires() {
                          scheduler.schedule(task.release());
                      })
        {
            scheduler.schedule(task.release());
        }
        else
        {
            scheduler.schedule(std::move(task));
        }
    }
}// namespace koala::co

#endif// TASK_HPP