#pragma once
#ifndef ACCEPTOR_H
#include "EventL.h"
#include "Socket.h"
#include "Channel.h"
#include "Connection.h"
#include "functional"

class Connection;

class Acceptor
{
private:
    EventLoop *loop_;
    Socket servsock_;
    Channel acceptchannel_;
    std::function<void(std::unique_ptr<Socket>)> newconnectioncb_;
public:
    Acceptor(EventLoop *loop,const std::string &ip,uint16_t port);
    ~Acceptor();

    void new_connection(); // 处理新连接
    void set_newconnection(std::function<void(std::unique_ptr<Socket>)> fn);
};





#endif // !ACCEPTOR_H
