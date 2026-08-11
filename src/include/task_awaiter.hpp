#ifndef TASK_AWAITER_HPP
#define TASK_AWAITER_HPP

#include <coroutine>
#include <utility>

namespace koala::co
{

    template<typename Result, typename Executor>
    class Task;

    template<typename Result, typename Executor>
    class TaskPromise;

    template<typename Result, typename Executor>
    class TaskAwaiter
    {
    public:
        using DownstreamTask = Task<Result, Executor>;

    public:
		template<typename U>
        TaskAwaiter(U &&downstream_task)
        : m_downstream_task{downstream_task}
        {
        }

    public:
        static bool await_ready() noexcept
        {
            return false;
        }

        template<typename UpstreamPromise>
        void await_suspend(std::coroutine_handle<UpstreamPromise> upstream_handle)
        {
            m_downstream_task.set_upstream(upstream_handle);
            m_downstream_task.run();
        }

        Result &await_resume()
        {
            return m_downstream_task.result_or_throw();
        }

    private:

		// the problem is not the life of DownstreamTask
		// expression co_await recv() equals the following 
		//
		//
		// await_transform(task)
        DownstreamTask& m_downstream_task;
    };
}// namespace koala::co


#endif// TASK_AWAITER_HPP