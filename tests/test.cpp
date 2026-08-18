#include "task.hpp"
#include "various_executor.hpp"

#include <chrono>
#include <iostream>
#include <string>
#include <thread>
#include <unistd.h>


using namespace std;
using namespace std::chrono_literals;
using namespace koala::co;

struct Bar
{
    Bar()
    {
        std::cout << gettid() << "  Construct\n";
    }

    Bar(const Bar &)
    {
        std::cout << gettid() << "  Copy Construct\n";
    }

    Bar(Bar &&)
    {
        std::cout << gettid() << "  Move Construct\n";
    }
};

NestedTask<Bar, NewThreadExecutor> new_thread_test()
{
    // this_thread::sleep_for(2s);

    co_return Bar{};
}

NestedTask<void, InlineExecutor> inline_executor_test()
{
    std::cout << "Inline\n";

    co_return;
}

TopTask<void, LocalLoopExecutor> loop_executor_test(LocalLoopExecutor &executor)
{
    std::cout << "Begin\n";

    co_await inline_executor_test();

    co_await new_thread_test();

    std::cout << "End\n";
}

int main()
{
    LocalLoopExecutor le;

    auto task = loop_executor_test(le)
                .finally([&]()
                         {
                             le.stop();
                         })
                .finally([]()
                         {
                             std::cout << "wo cao\n";
                         });

    task.dispatch_to_executor();

    le.run();

    std::cout << "Loop stopped\n";
}