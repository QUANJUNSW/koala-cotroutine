#ifndef TASK_AWAITER_HPP
#define TASK_AWAITER_HPP

#include "upstream_awaiter.hpp"

#include <coroutine>
#include <utility>

namespace koala::co
{

    template<typename Result, typename Executor>
    class NestedTask;

    template<typename Result, typename Executor>
    class NestedTaskPromise;

    template<typename Result, typename Executor, bool IS_LEFT_REF>
    class TaskAwaiter
    {
    public:
        using DownstreamTask = std::conditional_t<IS_LEFT_REF,
                                                  NestedTask<Result, Executor> &,
                                                  NestedTask<Result, Executor> &&>;

    public:
        TaskAwaiter(DownstreamTask downstream_task)
        : m_downstream_task{std::forward<DownstreamTask>(downstream_task)}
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
            Upstream uh;
            uh.set_upstream(upstream_handle);

            m_downstream_task.finally([=]()
                                      {
                                          uh.resume();
                                      });

            m_downstream_task.initialize_completed();
            m_downstream_task.run();
        }

    public:
        decltype(auto) await_resume()
        {
            if constexpr (IS_LEFT_REF)
            {
                return m_downstream_task.result_or_throw();
            }
            else
            {
                return std::move(m_downstream_task).result_or_throw();
            }
        }

    private:
        DownstreamTask m_downstream_task;
    };
}// namespace koala::co


#endif// TASK_AWAITER_HPP