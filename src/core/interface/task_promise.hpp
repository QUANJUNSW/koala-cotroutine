#ifndef TASK_PROMISE_HPP
#define TASK_PROMISE_HPP

#include "completion_awaiter.hpp"
#include "result.hpp"
#include "task_awaiter.hpp"

#include <coroutine>
#include <utility>

namespace koala::co
{
    template<result Result>
    class Task;

    // for sematic meaning, the Result parameter is need even if it is not used in
    // the class
    template<result Result>
    class TaskPromise : public ResultStorage<Result>
    {
    public:
        Task<Result> get_return_object()
        {
            return {std::coroutine_handle<TaskPromise<Result>>::from_promise(*this)};
        }


    public:
        static std::suspend_always initial_suspend() noexcept
        {
            return {};
        }

        CompletionAwaiter final_suspend() noexcept
        {
            return {};
        }

    public:
        template<typename Task>
        static auto await_transform(Task &&task) noexcept
        {
            return SubTaskAwaiter<decltype(task)>{std::forward<Task>(task)};
        }

    public:
        void set_continuation(std::coroutine_handle<> new_continuation) noexcept
        {
            m_continuation = new_continuation;
        }

        auto get_continuation() noexcept
        {
            return m_continuation;
        }

    private:
        std::coroutine_handle<> m_continuation = std::noop_coroutine();
    };

}// namespace koala::co

#endif// TASK_PROMISE_HPP