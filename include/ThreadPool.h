#pragma once

#include "vector"
#include "thread"
#include "functional"
#include "future"
#include "atomic"
#include "queue"
#include "time.h"
#include "mutex"
#include "condition_variable"
#include <unistd.h>
#include <sys/syscall.h>
#include <unistd.h>

class ThreadPool
{
private:
    std::vector<std::thread> threads_;  // 线程池
    std::queue<std::function<void()>> taskqueue_;// 任务队列
    std::mutex mutex_;  // 互斥锁
    std::condition_variable condition_; // 条件变量,用于线程间通信
    std::atomic_bool stop_; // 停止标志,原子操作
    std::string threadtype_;// 线程类型IO,WORK
public:
    ThreadPool(size_t threadnum,const std::string& threadtype);// 构造函数,初始化线程池

    void addtask(std::function<void()> task);// 添加任务到任务队列

    void show(int no,const std::string &str);// 显示线程池信息

    size_t size();// 获取线程池大小
    ~ThreadPool();
    void stop();// 停止线程池
};

