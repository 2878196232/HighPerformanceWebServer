#pragma once
#ifndef CHANNEL_H
#define CHANNEL_H
#include <string>
#include "Epoll.h"
#include "InetAddress.h"
#include "Socket.h"
#include "sys/epoll.h"
#include <functional>
#include "EventL.h"
#include "Connection.h"
class EventLoop;
class Connection;

class Channel
{
private:
    int fd_ = -1;
    EventLoop *loop_ = nullptr;
    bool in_epoll_ = false;
    uint32_t events_ = 0; // EPOLLIN | EPOLLOUT | EPOLLRDHUP 需要监视的事件
    uint32_t revents_ = 0; // EPOLLIN | EPOLLOUT已经发生的事件

    std::function<void()> read_callback_; // 读事件回调函数
    std::function<void()> close_callback_;
    std::function<void()> error_callback_;
    std::function<void()> write_callback_;


public:
    Channel(EventLoop *loop,int fd);
    ~Channel();
    
    int fd() const;// 获取文件描述符
    void enable_reading();// 启用读事件
    void disable_reading(); //取消读事件
    void enable_writing();
    void disable_writing();
    void disable_all(); // 取消所有事件
    void remove(); // 从epoll中删除
    void set_in_epoll();// 设置是否在epoll中
    void set_not_in_epoll();// 设置是否在epoll中
    void set_events(int events);// 设置需要监视的事件
    void set_et();// 设置边缘触发
    bool is_in_epoll() const;// 是否在epoll中
    uint32_t events() const;// 需要监视的事件
    void set_revents(uint32_t revents);// 设置已经发生的事件
    uint32_t revents() const;// 已经发生的事件


    void handle_event(); // 处理事件
    //void on_message(); // 处理消息
    void set_read_callback(std::function<void()> fn); // 设置读事件回调函数
    void set_close_callback(std::function<void()> fn); 
    void set_error_callback(std::function<void()> fn); 
    void set_write_callback(std::function<void()> fn); 
};




#endif // CHANNEL_H
