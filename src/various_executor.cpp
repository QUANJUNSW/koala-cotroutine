#include "various_executor.hpp"

#include <thread>

namespace koala::co
{
    void InlineExecutor::execute(std::coroutine_handle<> h) noexcept
    {
        h.resume();
    }

    void NewThreadExecutor::execute(std::coroutine_handle<> h)noexcept
    {
        std::thread([=]()
                    {
                        h.resume();
                    })
        .detach();
    }

    void BasicLoopExecutor::execute(std::coroutine_handle<> handle)noexcept
    {
        {
            std::unique_lock<std::mutex> lock{m_mutex};
            m_handles.emplace_back(handle);
        }
        m_cv.notify_one();
    }

    void BasicLoopExecutor::run()
    {
        m_running.test_and_set(std::memory_order_release);

        while (m_running.test(std::memory_order_acquire))
        {
            std::unique_lock<std::mutex> lock{m_mutex};
            m_cv.wait(lock, [this]()
                      {
                          return !m_handles.empty();
                      });

            auto handle = m_handles.back();
            m_handles.pop_back();

            lock.unlock();

            handle.resume();
        }
    }

    void BasicLoopExecutor::stop()
    {
        m_running.clear(std::memory_order_release);
    }
	
    void LocalLoopExecutor::run()
    {
        BasicLoopExecutor::run();
    }

    void NewThreadLoopExecutor::run()
    {
        std::thread([this]()
                    {
                        BasicLoopExecutor::run();
                    })
        .detach();
    }
}// namespace koala::co
