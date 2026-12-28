#include <iostream>
#include <thread>

int main()
{
    std::thread t([](){
        //这里的局部变量, 线程函数结束就销毁, 不用等join
        int a = 0;
        for (a = 0; a != 1000000000; ++a)
        {
            continue;
        }
        std::cout << "Thread is running!\n";
    });

    std::cout << std::boolalpha << t.joinable() << "\n";        //输出true, t关联着线程
    t.join();       //阻塞等待线程结束->回收系统资源->解绑 t 对象
    std::cout << "OK!" << std::endl;
    std::cout << t.joinable() << "\n";        //输出false: t已是空对象, 不关联任何线程

    //t 对象本身还存在, 只是不再等 join 了
    // 可以给它重新赋值一个新线程 
    t = std::thread([](){
        std::cout << "new thread\n";
    });
    std::cout << t.joinable() << "\n";      //又变成 true
    t.join();

    return 0;
}
