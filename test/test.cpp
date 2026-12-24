#include "loop_exec.hpp"
#include "task.hpp"
#include "task_promise.hpp"

#include <iostream>
#include <string>
#include <thread>


using namespace std;
using namespace koala::co;

Task<int> get_user_id()
{
    std::this_thread::sleep_for(2s);
    co_return 10000;
}

Task<std::string> get_usr_name()
{
    std::this_thread::sleep_for(2s);

    co_return "yyz";
}

Task<void> validate_user()
{
    std::cout << "Validate\n";

    co_return ;
}

Task<void> pipe(LocalLoop& ll)
{
	co_await validate_user();
    
    auto id = co_await get_user_id();


    std::cout << "ID: " << id << '\n';

    auto name_task = get_usr_name();

    auto &&name = co_await name_task;

    std::cout << "Name: " << name << '\n';

    ll.request_stop();
}

int main()
{
    LocalLoop ll;

	exec_on(ll, pipe(ll));
    
    ll.block();
}