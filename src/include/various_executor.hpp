#ifndef VARIOUS_EXECUTOR_HPP
#define VARIOUS_EXECUTOR_HPP

#include <coroutine>

#include <atomic>
#include <condition_variable>
#include <mutex>
#include <vector>

namespace koala::co
{
    // merely used, only for test or debug
    class InlineExecutor
    {
    public:
        constexpr static bool PERMIT_NESTED_TASK = false;

    public:
        // just line its name "inline", it immediately resume the handle
        static void execute(std::coroutine_handle<> handle) noexcept;
    };

    class NewThreadExecutor
    {
    public:
        constexpr static bool PERMIT_NESTED_TASK = false;

    public:
        void execute(std::coroutine_handle<> handle)noexcept;
    };

    class BasicLoopExecutor
    {
    public:
        constexpr static bool PERMIT_NESTED_TASK = true;

    public:
        void execute(std::coroutine_handle<> handle)noexcept;

    protected:
        void run();

	public:
        void stop();

    private:
        std::vector<std::coroutine_handle<>> m_handles;
        std::mutex m_mutex;
        std::condition_variable m_cv;
        std::atomic_flag m_running;
    };

    class LocalLoopExecutor : public BasicLoopExecutor
    {
    public:
        void run();
    };

    class NewThreadLoopExecutor : public BasicLoopExecutor
    {
    public:
        void run();
    };
}// namespace koala::co

#endif// VARIOUS_EXECUTOR_HPP