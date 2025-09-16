/*
class Buffer
{
private:
    std::string buf_;   //用于存放数据
public:
    Buffer();
    ~Buffer();

    void append(const char *data,size_t size);      //把数据追加到buf_中
    const char *data(); //返回buf_首地址
    void clear();       //清空Buffer
};
*/


#include"Buffer.h"



Buffer::Buffer(uint16_t sep):sep_(sep)
{
}

Buffer::~Buffer()
{
}

void Buffer::append(const char *data,size_t size)      //把数据追加到buf_中
{
    buf_.append(data,size);
}

void Buffer::appendwithSep(const char*data,size_t size)
{
    if(sep_==0) // sep_为0表示不需要添加分隔符
    {
        buf_.append(data,size);//直接添加数据
    }
    else if(sep_ == 1)
    {
        buf_.append((char *)&size,4);//添加4字节的头部，表示数据长度
        buf_.append(data,size);
    }
    else
    {
        buf_.append(data,size);
        buf_.append((char *)&sep_,2);//添加2字节的分隔符
    }

}

void Buffer::erase(size_t pos,size_t nn)
{
    buf_.erase(pos,nn);
}


size_t Buffer::size()
{
    return buf_.size();
}
const char *Buffer::data() //返回buf_首地址
{
    return buf_.data();
}
void Buffer::clear()       //清空Buffer
{
    buf_.clear();
}

bool Buffer::pickMessage(std::string &message)
{
    if (buf_.size()==0) return false;

    if (sep_==0)                  // 没有分隔符。
    {
        message=buf_;
        buf_.clear();
    }
    else if (sep_==1)          // 四字节的报头。
    {
    // Buffer.cpp pickMessage 修改（sep_=1时）
    uint32_t net_len;
    memcpy(&net_len, buf_.data(), 4);      // 读取网络序的长度
    int len = ntohl(net_len);              // 转换为主机序
    if (buf_.size() < 4 + len) return false; // 检查数据是否完整
    message = buf_.substr(4, len);         // 提取有效数据
    buf_.erase(0, 4 + len);                // 移除已解析部分
    }

    return true;
}
