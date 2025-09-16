#pragma once
#ifndef _INETADDRESS_H
#define _INETADDRESS_H

#include "arpa/inet.h" 
#include "netinet/in.h"
#include "string"

class InetAddress
{
private:
    sockaddr_in addr_;
public:
    InetAddress();
    InetAddress(const std::string &ip,uint16_t port);
    InetAddress(const sockaddr_in addr);//调用构造函数的时候顺便给成员函数用参数赋值更高效(与默认参数的写法要进行区分)
    ~InetAddress();
    //函数后加 const → 承诺“不修改对象状态”，允许在 const 对象上调用
    const char* ip() const;
    uint16_t port() const;
    const sockaddr* addr() const;
    void setaddr(sockaddr_in clientaddr);
};


#endif

