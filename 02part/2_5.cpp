/*
 * @brief 代码清单2.5 从函数内部返回std::thread对象
*/

#include <iostream>
#include <thread>

std::thread f()
{
    return std::thread([](){
        std::cout << "In f()\n";
    });
}

std::thread g()
{
    std::thread t([](){
        std::cout << "In g()\n";
    });
    return t;
}

int main()
{
    std::thread t = f();
    t.join();
    t = g();
    t.join();
    return 0;
}
