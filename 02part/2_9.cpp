/*
 * @brief 并行版的std::accumulate()的简单实现
*/

#include <numeric>
#include <thread>
#include <iostream>

template<typename Iterator, typename T>
struct Accumulate_block
{
    void operator()(Iterator first, Iterator last, T& result)
    {
        result = std::accumulate(first, last, result);
    }
}; //!struct Accumulate_block

template<typename Iterator, typename T>
T parallel_accumulate(Iterator first, Iterator last, T init)
{
    unsigned long const length = std::distance(first, last);
    if (!length)
    {
        return init;    //①
    }
    unsigned long const min_per_thread = 25;
    unsigned long const max_threads = (length + min_per_thread - 1) / min_per_thread;   //②
    unsigned long const hardware_threads = std::thread::hardware_concurrency();
    unsigned long const num_threads = std::min(hardware_threads != 0 ? hardware_threads : 2, max_threads);  //③
    unsigned long const block_size = length /num_threads;   //④
    std::vector<T> results(num_threads);
    std::vector<std::thread> threads(num_threads - 1);  //⑤
    Iterator block_start = first;
    for (unsigned long i = 0; i < (num_threads - 1); ++i)
    {
        Iterator block_end = block_start;
        std::advance(block_end, block_size);    //⑥
        threads[i] = std::thread(Accumulate_block<Iterator, T>(), block_start, block_end, std::ref(results[i]));    //⑦
        block_start = block_end;
    }
    Accumulate_block<Iterator, T>()(block_start, last, results[num_threads - 1 ]);

    for (auto& entry : threads)
    {
        entry.join();
    }
    return std::accumulate(results.begin(), results.end(), init);
}

int main()
{
    std::vector<int> vec{1, 2, 3, 4, 5, 6,};
    int result = parallel_accumulate(vec.begin(), vec.end(), 100);
    std::cout << result << std::endl;
    return 0;
}
