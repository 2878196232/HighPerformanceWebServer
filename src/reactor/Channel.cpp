#include "Channel.h"

/*
class Channel
{
private:
    int fd_ = -1;
    Epoll *ep_ = nullptr;
    bool in_epoll_ = false;
    uint32_t events_ = 0; // EPOLLIN | EPOLLOUT | EPOLLRDHUP 需要监视的事件
    uint32_t revents_ = 0; // EPOLLIN | EPOLLOUT已经发生的事件



public:
    Channel(Epoll *ep,int fd);
    int fd() const;// 获取文件描述符
    void set_fd(int fd);// 设置文件描述符
    void enable_reading();// 启用读事件
    void set_in_epoll(bool in);// 设置是否在epoll中
    void set_events(int events);// 设置需要监视的事件
    bool is_in_epoll() const;// 是否在epoll中
    uint32_t events() const;// 需要监视的事件
    uint32_t revents() const;// 已经发生的事件
    ~Channel();
};

*/

Channel::Channel(EventLoop *loop, int fd) : loop_(loop), fd_(fd) {}

Channel::~Channel() {}//不能关闭fd_因为fd_不属于Channel类

int Channel::fd() const 
{
    return fd_;
}

void Channel::set_et() 
{
    events_ |= EPOLLET;
}

void Channel::enable_reading() 
{
    events_ |= EPOLLIN;
    loop_->updatechannel(this);
}

void Channel::disable_reading()
{
    events_ &= ~EPOLLIN;
    loop_->updatechannel(this);
}

void Channel::enable_writing()
{
    events_ |= EPOLLOUT;
    loop_->updatechannel(this);
}

void Channel::disable_writing()
{
    events_ &= ~EPOLLOUT;
    loop_->updatechannel(this);
}

void Channel::disable_all() // 取消所有事件
{
    events_ = 0;
    loop_->updatechannel(this);
}

void Channel::remove() // 从epoll中删除
{
    disable_all();
    loop_->removeChannel(this);// 从epoll中删除
}

void Channel::set_in_epoll() 
{
    in_epoll_ = true;
}

void Channel::set_not_in_epoll()
{
    in_epoll_ = false;
}

void Channel::set_events(int events) 
{
    events_ = events;
}

bool Channel::is_in_epoll() const 
{
    return in_epoll_;
}

uint32_t Channel::events() const
 {
    return events_;
}

uint32_t Channel::revents() const 
{
    return revents_;
}

void Channel::set_revents(uint32_t revents) 
{
    revents_ = revents;
}

void Channel::handle_event() 
{
    if (revents() & EPOLLRDHUP)// EPOLLRDHUP：对端关闭连接或者半关闭
    {
        close_callback_();
    }
    else if (revents() & (EPOLLIN | EPOLLPRI))// EPOLLIN：普通数据可读；EPOLLPRI：带外数据（几乎不用）
    {
        read_callback_();// 调用读事件回调函数
    }
    else if (revents() & EPOLLOUT)// EPOLLOUT：普通数据可写
    {
        write_callback_();
    }
    else
    {
        error_callback_();
    }
}

void Channel::set_read_callback(std::function<void()> fn)
{
    read_callback_ = std::move(fn);
}

void Channel::set_close_callback(std::function<void()> fn)
{
    close_callback_ = std::move(fn);
}

void Channel::set_error_callback(std::function<void()> fn)
{
    error_callback_ = std::move(fn);
}

void Channel::set_write_callback(std::function<void()> fn)
{
    write_callback_= std::move(fn);
}