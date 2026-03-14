/*
class EchoServer
{
private:
    TcpServer tcpserver_;
public:
    EchoServer(const std::string &ip,uint16_t port);
    ~EchoServer();

    void Start();
    void HandleNewConnection(Socket*clientsock); // 处理新连接
    void HandleClose(spConnection conn);
    void HandleError(spConnection conn);
    void HandleMessage(spConnection conn,std::string message);
    void HandleSend(spConnection conn);
    void HandleTimeOut(EventLoop *loop);
};
*/


#include "EchoServer.h"

EchoServer::EchoServer(const std::string &ip,uint16_t port,int subthread,int workthreadnum):tcpserver_(ip,port,subthread),threadpool_(workthreadnum,"WORK")
{
    tcpserver_.set_new_connectioncallback(std::bind(&EchoServer::HandleNewConnection,this,std::placeholders::_1));
    tcpserver_.set_close_connectioncallback(std::bind(&EchoServer::HandleClose,this,std::placeholders::_1));
    tcpserver_.set_error_connectioncallback(std::bind(&EchoServer::HandleError,this,std::placeholders::_1));
    tcpserver_.set_messagecallback(std::bind(&EchoServer::HandleMessage,this,std::placeholders::_1,std::placeholders::_2));
    tcpserver_.set_send_completecallback(std::bind(&EchoServer::HandleSendComplete,this,std::placeholders::_1));
    tcpserver_.set_epoll_timeoutcallback(std::bind(&EchoServer::HandleTimeOut,this,std::placeholders::_1));   
}

EchoServer::~EchoServer()
{

}

void EchoServer::Start()
{
    tcpserver_.start();
}

void EchoServer::Stop() // 优雅关闭服务器
{
    threadpool_.stop();
    tcpserver_.stop();
}

void EchoServer::HandleNewConnection(spConnection conn) // 处理新连接
{

    //std::cout<<"New Connection Come in\n"<<std::endl;
//    printf("EventLoop::HandleNewConnection() thread %ld\n",syscall(SYS_gettid));
    printf("%s New Connection(fd=%d) ip = %s,port = %d\n",Timestamp::now().tostring().c_str(),conn->fd(),conn->ip().c_str(),conn->port());
}

void EchoServer::HandleClose(spConnection conn)
{
    //std::cout<<"EchoServer conn Closed\n"<<std::endl;
    printf("%s Connection Close(fd=%d) ip = %s,port = %d\n",Timestamp::now().tostring().c_str(),conn->fd(),conn->ip().c_str(),conn->port());
}

void EchoServer::HandleError(spConnection conn)
{
    printf("Connection error(fd=%d) ip = %s,port = %d\n",conn->fd(),conn->ip().c_str(),conn->port());
    //std::cout<<"EchoServer "<<conn->fd()<<"conn Error\n"<<std::endl;
}

void EchoServer::HandleMessage(spConnection conn,std::string& message)
{
//    printf("EventLoop::HandleMessage() thread %ld\n",syscall(SYS_gettid));
    if(threadpool_.size() == 0)
    {
        //没有线程池，直接在当前线程处理业务
        OnMessage(conn,message);
    }
    else
    {
        // 有线程池，在线程池中处理业务
        threadpool_.addtask(std::bind(&EchoServer::OnMessage,this,conn,message));
    }

}

void EchoServer::OnMessage(spConnection conn,std::string& message)// 业务处理函数
{
    // 业务处理
    // printf("%s New Connection(fd=%d) ip = %s,port = %d\n",
    //    Timestamp::now().tostring().c_str(),
    //    conn->fd(),
    //    conn->ip().c_str(),
    //    conn->port());

    message = "reply:"+message;

    conn->send(message.data(),message.size());    
}

void EchoServer::HandleSendComplete(spConnection conn)
{
    //std::cout<<"Message Send Complete"<<std::endl;
}

void EchoServer::HandleTimeOut(EventLoop *loop)
{
    //std::cout<<"EchoServer TimeOut"<<std::endl;
}

