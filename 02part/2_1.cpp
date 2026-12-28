#include <iostream>
#include <thread>

struct func {
    int& i;
    func(int& i_) : i(i_) {}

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

void oops()
{
    int some_local_state = 100;
    func my_func(some_local_state);

    std::thread my_thread(my_func);
    my_thread.detach();
    // my_thread.join();
}


int main()
{
    oops();

    // int i = 100;
    // func cc(i);
    // std::cout << cc.i << std::endl;
    // i = 101;
    // std::cout << cc.i << std::endl;

    return 0;
}
