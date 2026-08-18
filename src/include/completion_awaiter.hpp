#ifndef COMPLETION_AWAITER_HPP
#define COMPLETION_AWAITER_HPP

#include <coroutine>
#include <functional>
#include <utility>
#include <vector>

namespace koala::co
{
    using FinallyCallBack    = std::function<void()>;
    using FinallyCallBackVec = std::vector<FinallyCallBack>;

    class CompletionAwaiter
    {
    public:
        CompletionAwaiter(FinallyCallBackVec &&finally_callback_vec)
        : m_finally_callback_vec{std::move(finally_callback_vec)}
        {
        }

    public:
        static bool await_ready() noexcept
        {
            return false;
        }

        void await_suspend([[maybe_unused]] std::coroutine_handle<> h) noexcept
        {
            try
            {
                for (auto &func: m_finally_callback_vec)
                {
                    func();
                }
            }
            catch (...)
            {
            }
        }

        static void await_resume() noexcept
        {
        }

    private:
        FinallyCallBackVec m_finally_callback_vec;
    };
}// namespace koala::co


#endif// COMPLETION_AWAITER_HPP