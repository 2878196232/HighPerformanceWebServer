#pragma once
#ifndef _SOCKET_H
#define _SOCKET_H

#include "iostream"
#include "cstdio"
#include "cstring"
#include "cstdlib"
#include "unistd.h"
#include "netdb.h"
#include "sys/types.h"
#include "sys/socket.h"
#include "arpa/inet.h"
#include "InetAddress.h"


int creat_noblocking();

class Socket{
private:
    const int fd_;
    std::string ip_;
    uint16_t port_;
public:
    Socket(int fd);
    ~Socket();

    int fd() const;
    std::string ip() const;
    uint16_t port() const;
    void setipport(const std::string &ip,uint16_t port);
    void set_reuseaddr(bool on);
    void set_reuseport(bool on);
    void set_tcp_nodelay(bool on);
    void set_keepalive(bool on);
    void bind(const InetAddress & servaddr);
    void listen(int n=128);
    int accept(InetAddress &clientaddr);

};

#endif 