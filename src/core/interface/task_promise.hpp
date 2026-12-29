#ifndef KOALA_COROUTINE_TASK_PROMISE_HPP
#define KOALA_COROUTINE_TASK_PROMISE_HPP

#include "result.hpp"

#include <coroutine>

namespace koala::co
{
    template<result Result>
    class Task;

    class CompletionAwaiter
    {
    public:
        CompletionAwaiter() = default;

    public:
        static bool await_ready() noexcept
        {
            return false;
        }

        template<typename Promise>
        std::coroutine_handle<> await_suspend(std::coroutine_handle<Promise> h) noexcept
        {
            return h.promise().get_continuation();
        }

        static void await_resume() noexcept
        {
        }
    };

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


#endif
