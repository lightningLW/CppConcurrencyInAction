#include <iostream>
#include <thread>

void hello()
{
    std::cout << "Hello from thread!" << std::endl;
    std::cout << "son thread id: " << std::this_thread::get_id() << std::endl;
}

int main()
{
    std::cout << "main thread id: "<<std::this_thread::get_id() << std::endl;
    std::thread t(hello);
    t.join();
    return 0;
}