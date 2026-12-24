#ifndef KOALA_COROUTINE_LOOP_EXEC_HPP
#define KOALA_COROUTINE_LOOP_EXEC_HPP

#include <coroutine>
#include <vector>

namespace koala::co
{
    class LoopExecutor
    {
    public:
        LoopExecutor() = default;
        LoopExecutor(const LoopExecutor &)            = delete;
        LoopExecutor &operator=(const LoopExecutor &) = delete;

    public:
        void schedule(std::coroutine_handle<> co);

    protected:
        template<typename StopCondition>
        void run(StopCondition sc)
        {
            std::vector<std::coroutine_handle<>> executing_cos;

            while (!sc())
            {
                std::ranges::swap(m_ready_cos, executing_cos);

                for (auto co: executing_cos)
                {
                    try
                    {
                        co.resume();

                        if (co.done())
                        {
                            co.destroy();
                        }
                    }
                    catch (...)
                    {
                    }
                }

                executing_cos.clear();
            }
        }

    private:
        std::vector<std::coroutine_handle<>> m_ready_cos;
    };


    class LocalLoop
    : public LoopExecutor
    {
    public:
        void block();

    public:
        void request_stop() noexcept
        {
            m_stop_source = true;
        }

    private:
        bool m_stop_source = false;
    };


}// namespace koala::co

#endif