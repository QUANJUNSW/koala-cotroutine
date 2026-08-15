#ifndef COMPLETION_AWAITER_HPP
#define COMPLETION_AWAITER_HPP

#include <coroutine>
#include <functional>
#include <utility>
#include <vector>

namespace koala::co
{
    class CompletionAwaiter
    {
    public:
        CompletionAwaiter(std::vector<std::function<void()>> &finally_funcs)
        : m_completion_callbacks{std::move(finally_funcs)}
        {
        }

    public:
        static bool await_ready() noexcept
        {
            return false;
        }

        void await_suspend([[maybe_unused]] std::coroutine_handle<> h) noexcept
        {
            for (auto &func: m_completion_callbacks)
            {
                func();
            }
        }

        static void await_resume() noexcept
        {
        }

    private:
        std::vector<std::function<void()>> m_completion_callbacks;
    };
}// namespace koala::co


#endif// COMPLETION_AWAITER_HPP