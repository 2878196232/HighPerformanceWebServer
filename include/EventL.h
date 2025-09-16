#pragma once
#ifndef EVENTL_H
#define EVENTL_H

#include "Epoll.h"
#include "functional"
#include "unistd.h"
#include "sys/syscall.h"
#include "memory"
#include "queue"
#include "mutex"
#include <sys/eventfd.h>
#include <sys/timerfd.h>
#include <map>
#include "atomic"
#include "Connection.h"

class Epoll;
class Channel;
class Connection;

using spConnection = std::shared_ptr<Connection>;

class EventLoop
{
private:
    int timetvl_; // 定时器的时间间隔，单位秒
    int timeout_; // 连接的超时时间，单位秒
    std::unique_ptr<Epoll> ep_;
    std::function<void(EventLoop *)>epoll_timeoutcallback_;
    pid_t threadid_; // 记录当前loop所在线程的id
    std::queue<std::function<void()>>taskqueue_; // 存储需要在loop中执行的回调函数
    std::mutex mutex_; // 保护任务队列的线程安全
    int wakeupfd_; // 主要用于唤醒阻塞在epoll_wait上的线程
    std::unique_ptr<Channel> wakeupchannel_; // 用于监听wakeupfd_的可读事件
    int timefd_; // 用于定时器
    std::unique_ptr<Channel> timerchannel_; // 用于监听timefd_的
    bool mainloop_;
    std::mutex connmutex_; // 保护conns_的互斥锁
    std::map<int, spConnection> conns_; // 用于保存所有的连接,key是连接的fd,value是连接对象
    std::function<void(int)> timercallback_; // 超时回调函数
    std::atomic<bool> quit_; // 标志位，表示是否退出loop循环

public:
    EventLoop(bool mainloop,int timetvl=30,int timeout=60);
    ~EventLoop();

    void run(); 
    void stop(); // 停止loop循环
    void updatechannel(Channel *ch);                        // 把channel添加/更新到红黑树
    void removeChannel(Channel* ch);// 删除 Channel上，channel中有fd，也有需要监视的事件。
    void set_epoll_timeout(std::function<void(EventLoop *)> fn);

    bool isInLoopThread();//判断当前loop是否在自己的线程中

    void queueInLoop(std::function<void()> fn); // 把任务添加到任务队列中
    void wakeup(); // 用于唤醒loop所在线程
    void handlewakeup(); // 处理wakeupfd_的读事件

    void handletimer(); // 处理timefd_的读事件

    void addConnection(spConnection conn); // 添加连接
    void setTimeOutCallback(std::function<void(int)> fn) ; // 设置超时回调函数
};




#endif // !EVENTL_H
