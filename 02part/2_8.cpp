/*
 * @brief 生成多个线程, 并等待它们完成运行
*/

#include <vector>
#include <thread>
#include <iostream>

void do_work(unsigned id);

void f()
{
    std::vector<std::thread> threads;
    for (unsigned i = 0; i != 20; ++i)
    {
        threads.emplace_back(do_work, i);           //移动构造插入, 生成新线程
    }
    for (auto& entry : threads)                     //因为std::thread 是不可复制的, 所以使用引用访问
    {
        entry.join();
    }
}
