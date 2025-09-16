#include"InetAddress.h"

/*
class inetAddress
{
private:
    sockaddr_in addr_;
public:
    InetAddress(const std::string &ip,uint16_t port);
    InetAddress(const sockaddr_in addr):addr_(addr){};
    ~InetAddress();
    const char* ip() const;
    uint16_t port() const;
    const sockaddr* addr() const;

};
*/

InetAddress::InetAddress(){}

InetAddress::InetAddress(const std::string &ip,uint16_t port){
    addr_.sin_family = AF_INET;
    addr_.sin_addr.s_addr = inet_addr(ip.c_str());   // 绑定到指定本地 IP（也可用 INADDR_ANY 监听所有网卡）
    addr_.sin_port = htons(port);        // 绑定端口（网络序大端）
}

InetAddress::InetAddress(const sockaddr_in addr):addr_(addr){

}

const char* InetAddress::ip() const{
    return inet_ntoa(addr_.sin_addr);
}

uint16_t InetAddress::port() const{
    return ntohs(addr_.sin_port);
}

const sockaddr *InetAddress::addr() const{
    return (struct sockaddr *)&addr_;
}

void InetAddress::setaddr(sockaddr_in clientaddr) {
    addr_ = clientaddr;  // 设置客户端地址
}

InetAddress::~InetAddress(){

}