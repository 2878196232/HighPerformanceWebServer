#include "ThreadPool.h"


/*
class ThreadPool
{
private:
    std::vector<std::thread> threads_;  // 线程池
    std::queue<std::function<void()>> taskqueue_;// 任务队列
    std::mutex mutex_;  // 互斥锁
    std::condition_variable condition_; // 条件变量,用于线程间通信
    std::atomic_bool stop_; // 停止标志,原子操作
public:
    ThreadPool(size_t threadnum);// 构造函数,初始化线程池

    void addtask(std::function<void> task);// 添加任务到任务队列
    ~ThreadPool();
};
*/
// 构造函数,初始化线程池
ThreadPool::ThreadPool(size_t threadnum,const std::string &threadtype):stop_(false),threadtype_(threadtype)
{
    for(size_t i=0;i<threadnum;++i)
    {
        threads_.emplace_back([this]{
            printf("create:%s,addthreadid(%ld)\n",threadtype_.c_str(),syscall(SYS_gettid));
            // ...existing code...
            while(!stop_)
            {
                std::function<void()> task;
                {
                    std::unique_lock<std::mutex> lock(mutex_);
                    condition_.wait(lock,[this]{
                        return stop_ || !taskqueue_.empty();
                    });
                    if(stop_ && taskqueue_.empty())
                        return; // ← 修复：队列空且停止时直接退出线程
                    task = std::move(taskqueue_.front());
                    taskqueue_.pop();
                }
                //printf("%s(%ld) execute task!\n",threadtype_.c_str(),syscall(SYS_gettid));
                task();
            }
            // ...existing code...
        });
    }
}

void ThreadPool::addtask(std::function<void()> task)
{
    {
        std::lock_guard<std::mutex> lock(mutex_);
        taskqueue_.emplace(std::move(task));
    }
    condition_.notify_one();
}

size_t ThreadPool::size()
{
    return threads_.size();
}

ThreadPool::~ThreadPool()
{
    stop();
}

void ThreadPool::stop() // 停止线程池
{
    if(stop_.load()) // 已经停止
        return;
    stop_.store(true);
    condition_.notify_all();
    for(std::thread &thread:threads_)
    {
        if(thread.joinable())
            thread.join();
    }  
}
