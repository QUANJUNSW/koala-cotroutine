#ifndef TASK_HPP
#define TASK_HPP

#include "task_promise.hpp"

#include <coroutine>
#include <utility>

namespace koala::co
{
    template<typename Result, typename Executor>
    class TaskBase
    {
    public:
        using promise_type = TaskPromise<Result, Executor>;

    public:
        TaskBase(std::coroutine_handle<promise_type> h)
        : m_handle{h}
        {
        }

        TaskBase(const TaskBase &)            = delete;
        TaskBase &operator=(const TaskBase &) = delete;

        TaskBase(TaskBase &&other)
        : m_handle{other.m_handle}
        {
            other.m_handle = nullptr;
        }

        TaskBase &operator=(TaskBase &&other) = delete;

        ~TaskBase()
        {
            if (m_handle)
            {
                m_handle.destroy();
            }
        }

    public:
        template<typename UpstreamPromise>
        void set_upstream(std::coroutine_handle<UpstreamPromise> handle) noexcept
        {
            m_handle.promise().set_upstream(handle);
        }

        void run()
        {
            m_handle.promise().executor().execute(m_handle);
        }

    protected:
        std::coroutine_handle<promise_type> m_handle;
    };


    template<typename Result, typename Executor>
    class Task : public TaskBase<Result, Executor>
    {
    public:
        using TaskBase<Result, Executor>::TaskBase;

    public:
        Result &result_or_throw()
        {
            return this->m_handle.promise().result_or_throw();
        }
    };


    template<typename Executor>
    class Task<void, Executor> : public TaskBase<void, Executor>
    {
    public:
        using TaskBase<void, Executor>::TaskBase;

    public:
        void result_or_throw()
        {
            return this->m_handle.promise().result_or_throw();
        }
    };

}// namespace koala::co


#endif// TASK_HPP