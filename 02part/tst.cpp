/*
 * @brief 小测试用的
*/
#include <iostream>
#include <thread>

void func()
{
    std::cout << "servant thread id: " << std::this_thread::get_id() << std::endl;
}

int main()
{
    std::cout << "master thread id: " << std::this_thread::get_id() << std::endl;
    std::thread th(func);

    std::cout << "servant thread id(int main): " << th.get_id();
    if (th.joinable())
    {
        th.join();
    }
    std::cout << "servant thread id(int main): " << th.get_id();
    return 0;
}
