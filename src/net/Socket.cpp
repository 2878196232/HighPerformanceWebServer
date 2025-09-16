#include"Socket.h"
#include <netinet/tcp.h>
/*
class Socket{
private:
    const int fd_;

public:
    Socket(int fd);
    ~Socket();

    int fd() const;
    void set_reuseaddr(bool on);
    void set_reuseport(bool on);
    void set_tcp_nodelay(bool on);
    void set_keepalive(bool on);
    void bind(const InetAddress & servaddr);
    void listen(int n=128);
    void accept(InetAddress &clientaddr);

};
*/
int creat_noblocking()
{
    int listenfd = socket(AF_INET, SOCK_STREAM|SOCK_NONBLOCK, IPPROTO_TCP);
    if (listenfd < 0) {
        //perror("socket()");
        printf("%s %s %d listen socket create error:%d\n", __FILE__, __FUNCTION__, __LINE__, errno);
        exit(-1);
    }
    return listenfd;
}

std::string Socket::ip() const
{
    return ip_;
}

uint16_t Socket::port() const
{
    return port_;
}

Socket::Socket(int fd):fd_(fd)
{

}

Socket::~Socket()
{
    ::close(fd_);
}

int Socket::fd() const
{
    return fd_;
}

void Socket::setipport(const std::string &ip,uint16_t port)
{
    ip_ = ip;
    port_=port;
}

void Socket::set_reuseaddr(bool on)
{
    int optval = on ? 1 : 0;
    setsockopt(fd_, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));
}

void Socket::set_reuseport(bool on)
{
    int optval = on ? 1 : 0;
    setsockopt(fd_, SOL_SOCKET, SO_REUSEPORT, &optval, sizeof(optval));
}

void Socket::set_tcp_nodelay(bool on)
{
    int optval = on ? 1 : 0;
    setsockopt(fd_, IPPROTO_TCP, TCP_NODELAY, &optval, sizeof(optval));
}

void Socket::set_keepalive(bool on)
{
    int optval = on ? 1 : 0;
    setsockopt(fd_, SOL_SOCKET, SO_KEEPALIVE, &optval, sizeof(optval));
}

void Socket::bind(const InetAddress &servaddr)
{
    if (::bind(fd_, servaddr.addr(), (socklen_t)sizeof(sockaddr)) < 0) {
        //perror("bind()");
        printf("%s %s %d bind error:%d\n", __FILE__, __FUNCTION__, __LINE__, errno);
        exit(-1);
    }
    setipport(servaddr.ip(),servaddr.port());
}

void Socket::listen(int n)
{
    if (::listen(fd_, n) < 0) {
        //perror("listen()");
        printf("%s %s %d listen error:%d\n", __FILE__, __FUNCTION__, __LINE__, errno);
        exit(-1);
    }
}

int Socket::accept(InetAddress &clientaddr)
{
    sockaddr_in peeraddr;
    socklen_t len = sizeof(peeraddr);

    int clientfd = accept4(fd_, (sockaddr *)&peeraddr, &len,SOCK_NONBLOCK);

    if (clientfd < 0) {
        return -1;  //出错时返回 -1，不要操作 clientaddr
    }
    clientaddr.setaddr(peeraddr);  // 设置客户端地址
    
    return clientfd;
}