/*
class Epoll
{
private:
    int epollfd_; // epoll 实例的文件描述符
    epoll_event ev_; // 用于注册和接收事件的结构体
    std::vector<epoll_event> evs_; // 用于存储事件
public:
    Epoll();
    void addfd(int fd,uint32_t events);
    std::vector<epoll_event> loop(int timeout = -1);// -1 表示阻塞等待
    ~Epoll();
};
*/
#include "Epoll.h"

Epoll::Epoll() {
    epollfd_ = epoll_create(1);
    if (epollfd_ < 0) {
        perror("epoll_create");
        exit(-1);
    }
}

void Epoll::updateChannel(Channel* ch){
    epoll_event ev{};
    ev.data.ptr = ch;
    ev.events = ch->events();

    if (ch->is_in_epoll()) 
    {
        if (epoll_ctl(epollfd_, EPOLL_CTL_MOD, ch->fd(), &ev) < 0) 
        {
            perror("epoll_ctl EPOLL_CTL_MOD");
            exit(1);
        }
    } 
    else 
    {
        if (epoll_ctl(epollfd_, EPOLL_CTL_ADD, ch->fd(), &ev) < 0) 
        {
            perror("epoll_ctl EPOLL_CTL_ADD"); // ← 修正这里的提示
            exit(1);
        }
        ch->set_in_epoll();
    }
}

void Epoll::removeChannel(Channel* ch)
{
    if (!ch->is_in_epoll()) 
    {
        return; // 如果 Channel 不在 epoll 中，直接返回
    }
//    printf("removeChannel\n");  
    if (epoll_ctl(epollfd_, EPOLL_CTL_DEL, ch->fd(), nullptr) < 0) 
    {
        perror("epoll_ctl EPOLL_CTL_DEL");
        exit(1);
    }
    ch->set_not_in_epoll(); // 更新 Channel 状态
}

std::vector<Channel*> Epoll::loop(int timeout) {
    evs_.resize(1024); // 预分配空间
    int nfds = epoll_wait(epollfd_, evs_.data(), evs_.size(), timeout);
    if (nfds < 0) 
    {
        perror("epoll_wait");
        exit(1);
    }

    if (nfds == 0)//超时
    {
        return {};
    }
    
    evs_.resize(nfds); // 只保留有效事件

    std::vector<Channel*> activeChannels;
    for (int i = 0; i < nfds; ++i) {
        Channel* ch = static_cast<Channel*>(evs_[i].data.ptr);
        ch->set_revents(evs_[i].events); // 更新 Channel 的 revents
        activeChannels.emplace_back(ch);
    }
    
    return activeChannels;
}

Epoll::~Epoll() {
    close(epollfd_);
}
// 注意：在析构函数中关闭 epoll 实例的文件描述符
// 这将释放资源，避免内存泄漏。