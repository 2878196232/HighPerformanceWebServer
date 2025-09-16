#pragma once
#include "string"
#include "iostream"
#include <cstring>
#include <arpa/inet.h>
class Buffer
{
private:
    std::string buf_;   //用于存放数据
    const uint16_t sep_; // 用于分割数据包的标志
public:
    Buffer(uint16_t sep=1);
    ~Buffer();
    
    void append(const char *data,size_t size);      //把数据追加到buf_中
    void appendwithSep(const char*data,size_t size);
    void erase(size_t pos,size_t nn);
    const char *data(); //返回buf_首地址
    size_t size();
    void clear();       //清空Buffer
    bool pickMessage(std::string &message); // 从buf_中提取一个完整的数据包
};
