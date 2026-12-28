/*
 * @brief 利用RAII过程等待线程完结
*/
#include <iostream>
#include <thread>

class Thread_guard {
    std::thread& t;
public:
    explicit Thread_guard(std::thread& t_) : t(t_) {}
    Thread_guard(Thread_guard const&) = delete;
    Thread_guard& operator=(Thread_guard const&) = delete;

    ~Thread_guard()
    {
        if (t.joinable())
        {
            t.join();
        }
    }
}; //!class Thread_guard

struct Func {
    int& i;
    Func(int& i_) : i(i_) {}

    void operator()()
    {
        for (unsigned j = 0; j < 1000000; ++j)
        {
            do_something(i);
        }
    }
    void do_something(int i)
    {
        if (i % 100 == 0)
        {
            std::cout << i << std::endl;
        }
    }
}; //!struct func

void f()
{
    int some_local_state = 0;
    Func my_func(some_local_state);
    std::thread t(my_func);
    Thread_guard g(t);
    //...
}

int main()
{
    f();
    return 0;
}
