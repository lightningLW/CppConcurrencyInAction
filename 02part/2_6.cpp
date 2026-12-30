/*
 * @brief: scoped_thread类, 离开其对象所在的作用域前,确保线程已经完结
 * @note 此例与代码2_3相似，不过，这里直接向 scoped_thread 的构造函数传入新线程，而非为其创建单独的具名变量。
*/

#include <iostream>
#include <thread>

class Scoped_thread {
    std::thread m_t;
public:
    explicit Scoped_thread(std::thread t) : m_t(std::move(t))
    {
        if (!m_t.joinable())
        {
            throw std::logic_error("No thread");
        }
    }

    Scoped_thread(const Scoped_thread&) = delete;

    Scoped_thread& operator=(const Scoped_thread&) = delete;

    ~Scoped_thread()
    {
        m_t.join();
    }
}; //!class Scoped_thread

struct Func;            //见2_3.cpp
void f()
{
    int some_local_state;
    Scoped_thread t{std::thread(Func(some_local_state))};
    //...
}
