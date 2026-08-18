#ifndef TASK_PROMISE_HPP
#define TASK_PROMISE_HPP

#include "completion_awaiter.hpp"
#include "executor.hpp"
#include "result.hpp"
#include "task_awaiter.hpp"

#include <coroutine>
#include <functional>
#include <type_traits>
#include <utility>
#include <vector>

namespace koala::co
{
    // for sematic meaning, the Result parameter is need even if it is not used in the class
    template<typename Result, typename Executor>
    class TaskPromiseBase
    {
    public:
        // because if task eagerly starts, the func set_finally may execute after the co_await final_suspend()
        // that is the task has completed
        static std::suspend_always initial_suspend() noexcept
        {
            return {};
        }

        /// @brief execute finally callbacks
        /// @details
        /// The callbacks must not be executed from return_value or
        /// return_void, because a callback may destroy the owning Task while the
        /// coroutine has not yet reached final_suspend.
        /// @return A CompletionAwaiter.

        CompletionAwaiter final_suspend() noexcept
        {
            return {std::move(m_finally_callback_vec)};
        }

    public:
        // for sematic reporting error, using a NestedTask template is more clear than an single template parameter U
        template<typename NestedTaskType>
        requires nested_task_spec<NestedTaskType>
        static auto await_transform(NestedTaskType &&nested_task) noexcept
        {
            static_assert(Executor::PERMIT_NESTED_TASK == true, "Do not support nested task");

            return NestedTaskAwaiter<decltype(nested_task)>{std::forward<NestedTaskType>(nested_task)};
        }

        // no await_transform for TopTask

    public:
        void append_finally(std::function<void()> &&func)
        {
            m_finally_callback_vec.emplace_back(std::move(func));
        }

    public:
        FinallyCallBackVec release_callbacks() noexcept
        {
            return std::move(m_finally_callback_vec);
        }

    protected:
        FinallyCallBackVec m_finally_callback_vec;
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
        requires(!std::is_same_v<Executor, std::remove_cvref_t<Args>> && ...)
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