#ifndef TASK_PROMISE_HPP
#define TASK_PROMISE_HPP

#include "completion_awaiter.hpp"
#include "dispatch_awaiter.hpp"
#include "executor.hpp"
#include "result.hpp"
#include "task_awaiter.hpp"
#include "upstream_awaiter.hpp"

#include <coroutine>
#include <functional>
#include <type_traits>
#include <utility>
#include <vector>

namespace koala::co
{
    // for sematic use, the Result parameter is need even if it is not used in the class
    template<typename Result, typename Executor>
    class TaskPromiseBase
    {
    public:
        static std::suspend_always initial_suspend() noexcept
        {
            return {};
        }

        CompletionAwaiter final_suspend() noexcept
        {
            return {m_completion_callbacks};
        }

    public:
        // for sematic reporting error, using a NestedTask template is more clear than an single template parameter U
        template<typename DownstreamResult, typename DownstreamExecutor>
        TaskAwaiter<DownstreamResult, DownstreamExecutor, true>
        await_transform(NestedTask<DownstreamResult, DownstreamExecutor> &downstream_task) noexcept
        {
            static_assert(Executor::PERMIT_NESTED_TASK == true, "Do not support nested task");

            return {downstream_task};
        }

        template<typename DownstreamResult, typename DownstreamExecutor>
        TaskAwaiter<DownstreamResult, DownstreamExecutor, false>
        await_transform(NestedTask<DownstreamResult, DownstreamExecutor> &&downstream_task) noexcept
        {
            static_assert(Executor::PERMIT_NESTED_TASK == true, "Do not support nested task");

            return {std::move(downstream_task)};
        }

        // no await_transform for TopTask

    public:
        void set_finally(std::function<void()> func)
        {
            m_completion_callbacks.emplace_back(std::move(func));
        }

    protected:
        std::vector<std::function<void()>> m_completion_callbacks;
    };

    template<typename Result, typename Executor>
    class NestedTaskPromise : public TaskPromiseBase<Result, Executor>,
                              public ResultStorage<Result>,
                              public ExecutorStorage<Executor>
    {
    public:
        NestedTaskPromise() = default;

        NestedTask<Result, Executor> get_return_object()
        {
            return {std::coroutine_handle<NestedTaskPromise>::from_promise(*this)};
        }

    public:
        template<typename UpstreamPromise>
        void set_upstream(std::coroutine_handle<UpstreamPromise> upstream_handle)
        {
            m_upstream.set_upstream(upstream_handle);
        }

    private:
        Upstream m_upstream;
    };


    // forward declaration
    template<typename Result, typename Executor>
    class TopTask;

    template<typename Result, typename Executor>
    class TopTaskPromise : public TaskPromiseBase<Result, Executor>,
                           public BlockedResultStorage<Result>,
                           public ExecutorStorage<Executor>
    {
    public:
        TopTaskPromise() = default;

        template<typename... Args>
        TopTaskPromise(Executor &executor, Args &&...)
        : ExecutorStorage<Executor>{executor}
        {
        }

    public:
        TopTask<Result, Executor> get_return_object()
        {
            return std::coroutine_handle<TopTaskPromise<Result, Executor>>::from_promise(*this);
        }
    };

}// namespace koala::co


#endif// TASK_PROMISE_HPP