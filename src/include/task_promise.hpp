#ifndef TASK_PROMISE_HPP
#define TASK_PROMISE_HPP

#include "executor.hpp"
#include "task_awaiter.hpp"

#include <coroutine>
#include <exception>
#include <functional>
#include <type_traits>
#include <utility>
#include <variant>

namespace koala::co
{
    class Upstream
    {
    private:
        using ResumeFunc = void(std::coroutine_handle<>);

    public:
        template<typename Result, typename Executor>
        void set_upstream(std::coroutine_handle<TaskPromise<Result, Executor>> handle) noexcept
        {
            m_handle  = handle;
            m_resumer = resume_func_template<Result, Executor>;
        }

    public:
        void resume()
        {
            std::invoke(m_resumer, m_handle);
        }

        explicit operator bool() const noexcept
        {
            return m_resumer;
        }

    private:
        template<typename Result, typename Executor>
        static void resume_func_template(std::coroutine_handle<> erased_handle)
        {
            using RealHandleType = std::coroutine_handle<TaskPromise<Result, Executor>>;

            RealHandleType real_handle = RealHandleType::from_address(erased_handle.address());

            auto &executor = real_handle.promise().executor();

            executor.execute(real_handle);
        }

    private:
        std::coroutine_handle<> m_handle;
        ResumeFunc *m_resumer = nullptr;
    };


    template<typename Result, typename Executor>
    class Task;

    // clang-format off
    template<typename T>
    concept valid_result_type = !std::is_same_v<std::remove_cvref_t<T>, std::exception_ptr> &&
    							!std::is_same_v<std::remove_cvref_t<T>, std::monostate>;
    // clang-format on


    template<valid_result_type Result>
    class ResultValue
    {
    public:
        template<typename U>
        void set_result(U &&u)
        {
            m_exception_ptr.template emplace<Result>(std::forward<U>(u));
        }

        void set_exception()
        {
            m_exception_ptr.template emplace<std::exception_ptr>(std::current_exception());
        }

        Result &result_or_throw()
        {
            if (std::holds_alternative<std::exception_ptr>(m_exception_ptr))
            {
                std::rethrow_exception(std::get<std::exception_ptr>(m_exception_ptr));
            }
            else
            {
                return std::get<Result>(m_exception_ptr);
            }
        }

    private:
        std::variant<std::monostate, Result, std::exception_ptr> m_exception_ptr;
    };

    template<>
    class ResultValue<void>
    {
    public:
        template<typename U>
        void set_result(U &&u) = delete;

        void set_exception()
        {
            m_exception_ptr = std::current_exception();
        }

        void result_or_throw()
        {
            if (m_exception_ptr)
            {
                std::rethrow_exception(m_exception_ptr);
            }
        }

    private:
        std::exception_ptr m_exception_ptr;
    };

    // otherwise, it will cause use after free
    // if the Upstream resume in return_xxx, this pointer will delete after upstream resume
    // and upon return_xxx end, the final_suspend will read this pointer
    class ResumerAwaiter
    {
    public:
        ResumerAwaiter(Upstream &uh)
        : m_upstream_co{uh}
        {
        }

    public:
        static bool await_ready() noexcept
        {
            return false;
        }

        void await_suspend([[maybe_unused]] std::coroutine_handle<>) noexcept
        {
            if (m_upstream_co)
            {
                Upstream uh = m_upstream_co;

                uh.resume();
            }
        }

        void await_resume() const noexcept
        {
        }

    private:
        Upstream &m_upstream_co;
    };

    template<co_executor Executor>
    class TaskPromiseBase
    {
    public:
        static std::suspend_always initial_suspend() noexcept
        {
            return {};
        }

        ResumerAwaiter final_suspend() noexcept
        {
            return {m_upstream};
        }

    public:
        Executor &executor() noexcept
        {
            return m_executor;
        }

    public:
        template<typename DownstreamResultType, typename DownstreamExecutor>
        TaskAwaiter<DownstreamResultType, DownstreamExecutor>
        await_transform(Task<DownstreamResultType, DownstreamExecutor> downstream_task)
        {
            return {std::move(downstream_task)};
        }

    public:
        template<typename UpstreamResultType, typename UpstreamExecutor>
        void set_upstream(std::coroutine_handle<TaskPromise<UpstreamResultType, UpstreamExecutor>> upstream_handle)
        {
            m_upstream.set_upstream(upstream_handle);
        }

    protected:
        Executor m_executor;
        Upstream m_upstream;
    };

    template<typename Result, typename Executor>
    class TaskPromise : public TaskPromiseBase<Executor>
    {
    public:
        Task<Result, Executor> get_return_object()
        {
            return {std::coroutine_handle<TaskPromise>::from_promise(*this)};
        }

        void unhandled_exception()
        {
            m_result.set_exception();
        }

        template<typename U>
        void return_value(U &&u)
        {
            m_result.set_result(std::forward<U>(u));
        }

    public:
        Result &result_or_throw()
        {
            return m_result.result_or_throw();
        }

    private:
        ResultValue<Result> m_result;
    };


    template<typename Executor>
    class TaskPromise<void, Executor> : public TaskPromiseBase<Executor>
    {
    public:
        Task<void, Executor> get_return_object()
        {
            return {std::coroutine_handle<TaskPromise>::from_promise(*this)};
        }

        void unhandled_exception()
        {
            m_result.set_exception();
        }

        static void return_void() noexcept
        {
        }

    public:
        void result_or_throw()
        {
            return m_result.result_or_throw();
        }

    private:
        ResultValue<void> m_result;
    };

}// namespace koala::co


#endif// TASK_PROMISE_HPP