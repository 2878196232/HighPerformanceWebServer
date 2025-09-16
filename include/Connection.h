#pragma once
#ifndef CONNECTION_H
#define CONNECTION_H
#include "EventL.h"
#include "Socket.h"
#include "Buffer.h"
#include "iostream"
#include "memory"
#include <atomic>
#include "Timestamp.h"

class EventLoop;
class Socket;
class Channel;
class Connection;

using spConnection = std::shared_ptr<Connection>; 

class Connection:public std::enable_shared_from_this<Connection>
{
private:
    EventLoop *loop_;
    std::unique_ptr<Socket> clientsock_;
    std::unique_ptr<Channel> clientchannel_;
    Buffer inputbuffer_;
    Buffer outputbuffer_;
    std::atomic<bool> disconnect_; // 是否正在写数据

    std::function<void(spConnection)> close_callback_;
    std::function<void(spConnection)> error_callback_;
    std::function<void(spConnection,std::string&)> massage_callback_;
    std::function<void(spConnection)> send_complete_;

    Timestamp last_active_; // 记录最后一次活跃时间
public:
    Connection(EventLoop *loop,std::unique_ptr<Socket> clientsock);
    ~Connection();
    int fd() const;
    std::string ip() const;
    uint16_t port() const;

    void on_message(); // 处理消息
    void close_callback();
    void error_callback();
    void write_callback();

    void set_closecallback(std::function<void(spConnection)> fn);
    void set_errorcallback(std::function<void(spConnection)> fn);
    void set_massage_callback(std::function<void(spConnection,std::string&)> fn);
    void set_send_completecallback(std::function<void(spConnection)> fn);

    void send(const char*data,size_t size);
    void sendInLoop(const char*data,size_t size); // 真正的发送数据函数
    bool timeout(size_t now,int val); // 判断是否超时
};



#endif // DEBUG