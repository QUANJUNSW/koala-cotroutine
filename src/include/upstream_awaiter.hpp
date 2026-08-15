#ifndef UPSTREAM_AWAITER_HPP
#define UPSTREAM_AWAITER_HPP

#include <coroutine>
#include <functional>

namespace koala::co
{
    class Upstream
    {
    private:
        using ResumeFunc = void(std::coroutine_handle<>);

    public:
        template<template<typename, typename> typename Promise,
                 typename Result,
                 typename Executor>
        void set_upstream(std::coroutine_handle<Promise<Result, Executor>> handle) noexcept
        {
            m_handle  = handle;
            m_resumer = resume_func_template<Promise, Result, Executor>;
        }

    public:
        void resume() const
        {
            std::invoke(m_resumer, m_handle);
        }

        explicit operator bool() const noexcept
        {
            return m_resumer;
        }

    private:
        template<template<typename, typename> typename Promise,
                 typename Result,
                 typename Executor>
        static void resume_func_template(std::coroutine_handle<> erased_handle)
        {
            using RealHandleType = std::coroutine_handle<Promise<Result, Executor>>;

            RealHandleType real_handle = RealHandleType::from_address(erased_handle.address());

            auto &executor = real_handle.promise().executor();

            executor.execute(real_handle);
        }

    private:
        std::coroutine_handle<> m_handle;
        ResumeFunc *m_resumer = nullptr;
    };

    // otherwise, it will cause use after free
    // if the Upstream resume in return_xxx, this pointer will delete after upstream resume
    // and upon return_xxx end, the final_suspend will read this pointer
    class UpstreamAwaiter
    {
    public:
        UpstreamAwaiter(Upstream &uh)
        : m_upstream{uh}
        {
        }

    public:
        static bool await_ready() noexcept
        {
            return false;
        }

        void await_suspend([[maybe_unused]] std::coroutine_handle<>) noexcept
        {
            // the upstream is suspended, the destruction of TaskAwaiter is immediate after the following expression
            // so it is safe to use a ref to the upstream

            if (m_upstream)
            {
                m_upstream.resume();
            }
        }

        void await_resume() const noexcept
        {
        }

    private:
        Upstream &m_upstream;
    };
}// namespace koala::co


#endif// UPSTREAM_AWAITER_HPP