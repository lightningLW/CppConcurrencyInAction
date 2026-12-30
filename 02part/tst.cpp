/*
 * @brief 小测试用的
*/
#include <iostream>
#include <thread>

struct Functor {
    int &i;
    Functor(int& i_) : i(i_) {}
    void operator()(int _i)
    {
        std::cout << "In son thread: " << i << "\n";
        i = _i;
        std::cout << "In son thread: " << i << "\n";
    }
}; //!strcut Functor

void func(int& param)
{
    param = 123;
}

void f(int i, std::string const& s)
{
    std::cout << i << ": " << s << "\n";
}

void oops(int some_param)
{
	char buffer[1024];
	sprintf(buffer, "%i", some_param);
	// std::thread t(f, 3, buffer);
	std::thread t(f, 3, std::string(buffer));
	t.detach();
    // t.join();
}

void update_data(int i, double& data)
{
    data = static_cast<double>(i);
}

void oops_again(int i)
{
    double data = 101;
    std::thread t(update_data, i, std::ref(data));
    t.join();
    std::cout << data << std::endl;
}

int main()
{
    // oops(123);
    std::cout << std::thread::hardware_concurrency() << std::endl;
    return 0;
}
