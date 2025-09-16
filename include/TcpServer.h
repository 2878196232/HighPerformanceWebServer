#pragma once
#ifndef TCPSERVER_H
#include "EventL.h"
#include "Socket.h"
#include "Channel.h"
#include "Acceptor.h"
#include "Connection.h"
#include "ThreadPool.h"
#include "map"
#include "memory"
#include "mutex"
//网络服务类
class TcpServer
{
private:
    std::unique_ptr<EventLoop> mainloop_;   
    Acceptor acceptor_;
    std::vector<std::unique_ptr<EventLoop>> subloops_;// 线程池中的EventLoop
    int threadnum_;              // 线程池中的线程数量
    ThreadPool threadpool_;    // 线程池
    std::mutex connmutex_;     // 保护conns_的互斥锁
    std::map<int,spConnection> conns_;
    std::function<void(spConnection)> newConnectionCB_;          // 回调EchoServer::HandleNewConnection()。
    std::function<void(spConnection)> closeConnectionCB_;        // 回调EchoServer::HandleClose()。
    std::function<void(spConnection)> errorConnectionCB_;         // 回调EchoServer::HandleError()。
    std::function<void(spConnection,std::string &message)> onMessageCB_;        // 回调EchoServer::HandleMessage()。
    std::function<void(spConnection)> sendCompleteCB_;            // 回调EchoServer::HandleSendComplete()。
    std::function<void(EventLoop*)>  timeOutCB_;                       // 回调EchoServer::HandleTimeOut()。

public:
    TcpServer(const std::string &ip,uint16_t port,int subthread);
    ~TcpServer();

    void start();
    void stop();
    void new_connection(std::unique_ptr<Socket> clientsock); // 处理新连接
    void close_connection(spConnection conn);
    void error_connection(spConnection conn);
    void message(spConnection conn,std::string message);
    void send_complete(spConnection conn);
    void epoll_timeout(EventLoop *loop);


    void set_new_connectioncallback(std::function<void(spConnection)> fn); // 处理新连接
    void set_close_connectioncallback(std::function<void(spConnection)> fn);
    void set_error_connectioncallback(std::function<void(spConnection)> fn);
    void set_messagecallback(std::function<void(spConnection, std::string&)> fn);
    void set_send_completecallback(std::function<void(spConnection)> fn);
    void set_epoll_timeoutcallback(std::function<void(EventLoop *)> fn);

    void removeConnection(int fd); // 删除连接
};

#endif 
