#ifndef DISPATCH_AWAITER_HPP
#define DISPATCH_AWAITER_HPP

namespace koala::co
{
    template<typename Executor>
    class DispatchAwaiter
    {
    public:
        DispatchAwaiter(Executor &executor)
        : m_executor{executor}
        {
        }

    public:
        static bool await_ready() noexcept
        {
            return false;
        }

        void await_suspend(std::coroutine_handle<> h)
        {
            m_executor.execute(h);
        }

        static void await_resume() noexcept
        {
        }

    private:
        Executor &m_executor;
    };
}// namespace koala::co


#endif// DISPATCH_AWAITER_HPP