#ifndef TASK_AWAITER_HPP
#define TASK_AWAITER_HPP

#include "common_utility.hpp"

#include <coroutine>
#include <utility>

namespace koala::co
{

    template<typename Result, typename Executor>
    class NestedTask;

    namespace detail
    {
        template<typename T>
        struct IsTemplateNestedTask : std::false_type
        {
        };

        template<typename Result, typename Executor>
        struct IsTemplateNestedTask<NestedTask<Result, Executor>> : std::true_type
        {
        };

    }// namespace detail

    template<typename T>
    concept nested_task_spec = detail::IsTemplateNestedTask<std::remove_cvref_t<T>>::value;


    template<typename NestedTaskRef>
    class NestedTaskAwaiter
    {
    public:
        NestedTaskAwaiter(NestedTaskRef task_ref)
        requires std::is_reference_v<NestedTaskRef> && nested_task_spec<NestedTaskRef>
        : m_task_ref{std::forward<NestedTaskRef>(task_ref)}
        {
        }

    public:
        static bool await_ready() noexcept
        {
            return false;
        }

        template<typename UpstreamPromise>
        void await_suspend(std::coroutine_handle<UpstreamPromise> upstream_handle)
        {
            m_task_ref.finally([=]()
                               {
                                   upstream_handle.promise().executor().execute(upstream_handle);
                               });

            m_task_ref.dispatch_to_executor();
        }

        decltype(auto) await_resume()
        {
            return std::forward<NestedTaskRef>(m_task_ref).result_or_throw();
        }

    private:
        NestedTaskRef m_task_ref;
    };

}// namespace koala::co


#endif// TASK_AWAITER_HPP