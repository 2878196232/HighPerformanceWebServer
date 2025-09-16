#pragma once

#include "TcpServer.h" 
#include "EventL.h"
#include "Connection.h"
#include "ThreadPool.h"

class EchoServer
{
private:
    TcpServer tcpserver_;
    ThreadPool threadpool_;// 工作线程池
public:
    EchoServer(const std::string &ip,uint16_t port,int subthread = 3,int workthreadnum = 0);
    ~EchoServer();

    void Start();

    void HandleNewConnection(spConnection conn); // 处理新连接
    void HandleClose(spConnection conn);
    void HandleError(spConnection conn);
    void HandleMessage(spConnection conn,std::string& message);
    void HandleSendComplete(spConnection conn);
    void HandleTimeOut(EventLoop *loop);

    void OnMessage(spConnection conn,std::string& message);// 业务处理函数

    void Stop();// 优雅关闭服务器
};

