#ifndef EXECUTOR_HPP
#define EXECUTOR_HPP

#include <concepts>
#include <coroutine>
#include <type_traits>
#include <utility>

namespace koala::co
{

    template<typename T>
    concept co_executor = requires(T &t, std::coroutine_handle<> handle) {
        { t.execute(handle) } noexcept -> std::same_as<void>;

        // if the executor need to co_await a NestedTask, it need to suspend the coroutine,
        // thus the lifetime of the executor must be longer than or equal to the coroutine,
        // so the executor will be stored in the way of reference
        { T::PERMIT_NESTED_TASK } -> std::convertible_to<bool>;
    };


    template<co_executor Executor>
    class ExecutorStorage
    {
    public:
        // for NestedTask
        ExecutorStorage()
        requires std::default_initializable<Executor> && (!Executor::PERMIT_NESTED_TASK)
        = default;

        // for TopTask
        ExecutorStorage(Executor &executor)
        requires(Executor::PERMIT_NESTED_TASK == true)
        : m_executor{executor}
        {
        }

    public:
        Executor &executor() noexcept
        {
            return m_executor;
        }

    private:
        using StorageType = std::conditional_t<Executor::PERMIT_NESTED_TASK, Executor &, Executor>;

    private:
        StorageType m_executor;
    };
}// namespace koala::co


#endif// EXECUTOR_HPP