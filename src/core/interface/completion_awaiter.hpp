#ifndef COMPLETION_AWAITER_HPP
#define COMPLETION_AWAITER_HPP

#include <coroutine>
namespace koala::co
{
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
}// namespace koala::co


#endif// COMPLETION_AWAITER_HPP