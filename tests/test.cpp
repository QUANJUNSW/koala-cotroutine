#include "executor.hpp"
#include "task.hpp"

#include <iostream>
#include <string>

using namespace std;

using namespace koala::co;

struct Bar
{
    Bar()
    {
        std::cout << this_thread::get_id() << "  Construct\n";
    }

    Bar(const Bar &)
    {
        std::cout << this_thread::get_id() << "  Copy Construct\n";
    }

    Bar(Bar &&)
    {
        std::cout << this_thread::get_id() << "  Move Construct\n";
    }
};

Task<Bar, NewThreadExecutor> send_task()
{
    Bar b;

    co_return b;
}

Task<string, NewThreadExecutor> recv_task()
{
    co_return string{"C++"};
}

Task<void, LocalExecutor> task_0()
{
    auto b = std::move(co_await send_task());

    co_return;
}

int main()
{
    using namespace std::literals::chrono_literals;

    auto task = task_0();

    task.run();

    this_thread::sleep_for(1s);

    task.result_or_throw();
}