#include "executor.hpp"

namespace koala::co
{
    void LocalExecutor::execute(std::coroutine_handle<> h)
    {
        h.resume();
    }


    void NewThreadExecutor::execute(std::coroutine_handle<> h)
    {
        std::thread([=]()
                    {
                        h.resume();
                    })
        .detach();
    }
}// namespace koala::co
