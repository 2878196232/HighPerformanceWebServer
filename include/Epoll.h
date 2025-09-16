#pragma once
#ifndef _EPOLL_H
#define _EPOLL_H

#include "stdio.h"
#include "stdlib.h"
#include "unistd.h"
#include "sys/epoll.h"
#include "sys/types.h"
#include "sys/socket.h"
#include "netinet/in.h"
#include "arpa/inet.h"
#include "fcntl.h"
#include "errno.h"
#include "string.h"
#include "vector"
#include "iostream"
#include "Channel.h"
class Channel;

class Epoll
{
private:
    int epollfd_; // epoll 实例的文件描述符
    epoll_event ev_; // 用于注册和接收事件的结构体
    std::vector<epoll_event> evs_; // 用于存储事件
public:
    Epoll();
    //void addfd(int fd,uint32_t events);
    //std::vector<epoll_event> loop(int timeout = -1);// -1 表示阻塞等待
    std::vector<Channel*> loop(int timeout = -1); // -1 表示阻塞等待
    void updateChannel(Channel* ch);// 添加或修改 Channel
    void removeChannel(Channel* ch);// 删除 Channel
    ~Epoll();
};

#endif 