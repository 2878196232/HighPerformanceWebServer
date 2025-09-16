#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/fcntl.h>
#include <sys/epoll.h>
#include <errno.h>
#include <ctime>


int main(int argc, char* argv[]) {
    
    if(argc != 3)
    {
        printf("usage:./client ip port");
        printf("example:./client 192.168.150.128 5005\r\n");
    }

    int sockfd;
    struct sockaddr_in servaddr;
    char buf[1024];
 
    if ((sockfd=socket(AF_INET,SOCK_STREAM,0))<0) { printf("socket() failed.\n"); return -1; }
    
    memset(&servaddr,0,sizeof(servaddr));
    servaddr.sin_family=AF_INET;
    servaddr.sin_port=htons(atoi(argv[2]));
    servaddr.sin_addr.s_addr=inet_addr(argv[1]);

    if (connect(sockfd, (struct sockaddr *)&servaddr,sizeof(servaddr)) != 0)
    {
        printf("connect(%s:%s) failed.\n",argv[1],argv[2]); close(sockfd);  return -1;
    }

    printf("connect ok.\n");
     printf("开始时间：%ld\n",time(0));
    for (int ii=0;ii<100000;ii++)
    {
        memset(buf,0,sizeof(buf));
        sprintf(buf,"这是第%d个超级女生。",ii);

        char tmpbuf[1024];                 // 临时的buffer，报文头部+报文内容。
        memset(tmpbuf,0,sizeof(tmpbuf));

        int len = strlen(buf);                 // 计算数据长度（主机序）
        uint32_t net_len = htonl(len);         // 转换为网络序（大端）
        memcpy(tmpbuf, &net_len, 4);           // 写入网络序的长度头
        memcpy(tmpbuf + 4, buf, len);          // 拼接数据内容
        send(sockfd, tmpbuf, 4 + len, 0);      // 发送完整报文

        recv(sockfd, &net_len, 4, 0);          // 读取服务器返回的网络序长度
        len = ntohl(net_len);              // 转换为主机序
        memset(buf, 0, sizeof(buf));
        if (len > sizeof(buf) - 1) len = sizeof(buf) - 1; // 防止缓冲区溢出
        recv(sockfd, buf, len, 0);             // 读取正确长度的数据
        buf[len] = '\0';                       // 确保字符串结束符（避免乱码）
        //printf("recv:%s\n", buf);
    }

    printf("结束时间：%ld\n",time(0));
} 
