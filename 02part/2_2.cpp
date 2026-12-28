#include <iostream>
#include <thread>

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
    try {
        // do_something_in_current_thread();
    } catch(...) {
        t.join();
        throw;
    }
    t.join();
}

int main()
{
    return 0;
}
