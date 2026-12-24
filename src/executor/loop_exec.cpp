#include "loop_exec.hpp"

#include <coroutine>

namespace koala::co
{
    void LoopExecutor::schedule(std::coroutine_handle<> co)
    {
        m_ready_cos.push_back(co);
    }

    void LocalLoop::block()
    {
        run([&]
            {
                return m_stop_source;
            });
    }

}// namespace koala::co