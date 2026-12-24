#ifndef TASK_AWAITER_HPP
#define TASK_AWAITER_HPP

#include "common_utility.hpp"

#include <coroutine>
#include <type_traits>
#include <utility>
namespace koala::co
{

    template<typename TaskRef>
    requires std::is_reference_v<TaskRef>
    class SubTaskAwaiter
    {
    public:
        using storage_t = std::conditional_t<std::is_lvalue_reference_v<TaskRef>, TaskRef, std::decay_t<TaskRef>>;

    public:
        SubTaskAwaiter(TaskRef &&task_ref)
        : m_task{std::forward<TaskRef>(task_ref)}
        {
        }

    public:
        static bool await_ready() noexcept
        {
            return false;
        }

        template<typename Promise>
        std::coroutine_handle<> await_suspend(std::coroutine_handle<Promise> previous_handle) noexcept
        {
            m_task.m_handle.promise().set_continuation(previous_handle);

            return m_task.m_handle;
        }

        auto &&await_resume()
        requires(!std::is_void_v<typename std::decay_t<TaskRef>::result_type>)
        {
            return util::forward_like<TaskRef>(m_task.m_handle.promise().result_or_throw());
        }

        void await_resume()
        {
            m_task.m_handle.promise().result_or_throw();
        }

    private:
        storage_t m_task;
    };

}// namespace koala::co


#endif// TASK_AWAITER_HPP