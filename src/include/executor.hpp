#ifndef EXECUTOR_HPP
#define EXECUTOR_HPP

#include <concepts>
#include <coroutine>
#include <thread>

namespace koala::co
{
    template<typename T>
    concept co_executor = requires(T &t, std::coroutine_handle<> h) {
        t.execute(h);

        // ENABLE_NESTED == false means this executor do not support suspend
        //{ T::ENABLE_NESTED } -> std::same_as<bool>;
    };

    class LocalExecutor
    {
    public:
        constexpr static bool ENABLE_NESTED = false;

    public:
        static void execute(std::coroutine_handle<> h);
    };

    class NewThreadExecutor
    {
    public:
        constexpr static bool ENABLE_NESTED = false;

    public:
        void execute(std::coroutine_handle<> h);
    };
}// namespace koala::co


#endif// EXECUTOR_HPP