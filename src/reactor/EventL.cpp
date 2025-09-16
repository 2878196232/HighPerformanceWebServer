/*
class EventLoop
{
private:
    Epoll* ep_;
public:
    EventLoop();
    ~EventLoop();

    void run(); 
    Epoll *ep();
};

*/

#include "EventL.h"

int CreatTimefd(int sec = 30)
{
    int timefd = ::timerfd_create(CLOCK_MONOTONIC, TFD_NONBLOCK | TFD_CLOEXEC);
    struct itimerspec timeout;
    memset(&timeout, 0, sizeof(timeout));
    timeout.it_value.tv_sec = sec; // 30秒后超时
    timeout.it_value.tv_nsec = 0;
    timerfd_settime(timefd, 0, &timeout, NULL); // 设置定时器
    return timefd;
}

EventLoop::EventLoop(bool mainloop,int timetvl,int timeout)
: ep_(new Epoll),
    mainloop_(mainloop),
    timetvl_(timetvl),
    timeout_(timeout),
    wakeupfd_(::eventfd(0, EFD_NONBLOCK | EFD_CLOEXEC)),
    wakeupchannel_(new Channel(this, wakeupfd_)),
    threadid_(0),
    timefd_(CreatTimefd(timetvl_)),
    timerchannel_(new Channel(this, timefd_)),
    quit_(false)

{
    wakeupchannel_->set_read_callback(std::bind(&EventLoop::handlewakeup, this));
    wakeupchannel_->enable_reading(); // 监听wakeupfd_的可读事件
    timerchannel_->set_read_callback(std::bind(&EventLoop::handletimer, this));
    timerchannel_->enable_reading(); // 监听wakeupfd_的可读事件
}

EventLoop::~EventLoop()
{
}

void EventLoop::run()
{
    threadid_ = syscall(SYS_gettid); // 获取当前线程的id
    while (quit_ == false)
    {
        std::vector<Channel *> channels = ep_->loop(-1);

        if(channels.size() == 0)
        {
            epoll_timeoutcallback_(this);
        }

        for(auto &ch:channels)
        {
            ch->handle_event();
        }
    }
}

void EventLoop::stop() // 停止loop循环
{
    quit_ = true;
    if (!isInLoopThread()) {
        wakeup(); // 如果在其他线程调用stop，唤醒loop所在的线程
    }
}

void EventLoop::updatechannel(Channel *ch)                        
{
    ep_->updateChannel(ch);
}

void EventLoop::removeChannel(Channel* ch)
{
    ep_->removeChannel(ch);
}

void EventLoop::set_epoll_timeout(std::function<void(EventLoop *)> fn)
{
    epoll_timeoutcallback_ = std::move(fn);
}

bool EventLoop::isInLoopThread()
{
    return threadid_ == syscall(SYS_gettid);
}

void EventLoop::queueInLoop(std::function<void()> fn)
{
    {
        std::lock_guard<std::mutex> lock(mutex_);
        taskqueue_.push(std::move(fn));
    }

    wakeup();// 唤醒loop所在线程，执行任务队列中的任务
}

void EventLoop::wakeup()
{
    uint64_t one = 1;
    ssize_t n = ::write(wakeupfd_, &one, sizeof(one));

}

void EventLoop::handlewakeup()
{
    //printf("handlewakeup(),threadid(%ld) 被调用\n",syscall(SYS_gettid));
    uint64_t one;
    ssize_t n = ::read(wakeupfd_, &one, sizeof(one));
    
    std::function<void()> fn;

    std::lock_guard<std::mutex> lock(mutex_);
    
    // 取出任务队列中的所有任务
    while (!taskqueue_.empty())
    {
        fn = std::move(taskqueue_.front());
        taskqueue_.pop();
        fn(); // 执行任务
    }
}
// 处理定时器事件,每次定时器超时后,重新设置定时器
void EventLoop::handletimer()
{
    struct itimerspec timeout;
    memset(&timeout, 0, sizeof(timeout));
    timeout.it_value.tv_sec = timetvl_;
    timeout.it_value.tv_nsec = 0;
    timerfd_settime(timefd_, 0, &timeout, NULL);

    if (mainloop_) {
        // 主loop不做超时清理
    } else {
//        printf("EventLoop::handletimer() threadid(%ld). fd", syscall(SYS_gettid));
        time_t now = time(NULL);

        std::vector<int> to_be_removed;
        {   // 只在这个作用域内持锁并遍历，收集需要删除的 fd
            std::lock_guard<std::mutex> lock(connmutex_);
            for (auto &p : conns_) {
                // p.first = fd, p.second = spConnection
                if (p.second->timeout(now, timeout_)) {
                    //printf(" %d", p.first);
                    to_be_removed.push_back(p.first);
                }
            }
            // 从 EventLoop 的 map 中删除（可以在这里也删除，或者下面统一删除）
            for (int fd : to_be_removed) {
                conns_.erase(fd);
            }
        } // 解锁

        // 在不持锁的情况下，通知 TcpServer 去删除全局 map（回调可能会做锁）
        for (int fd : to_be_removed) {
            if (timercallback_) timercallback_(fd);
        }
        //printf("\n");
    }
}

void EventLoop::addConnection(spConnection conn)
{
    std::lock_guard<std::mutex> lock(connmutex_); // 保护conns_的互斥锁
    conns_[conn->fd()] = conn;
}

void EventLoop::setTimeOutCallback(std::function<void(int)> fn) // 设置超时回调函数
{
    timercallback_ = std::move(fn);
}