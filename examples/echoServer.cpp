
#include "signal.h"
#include "EchoServer.h"

EchoServer *echoserver;

void Stop(int sig)
{
    printf("sig=%d\n",sig);
    echoserver->Stop();
    printf("EchoServer Stoping ... \n");
    delete echoserver;
    printf("delete echoserver ok\n");
    exit(0);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("usage: ./tcpepoll <ip> <port>\n");
        printf("example: ./tcpepoll 192.168.180.129 5005\n");
        return -1;
    }

    signal(SIGINT,Stop); // 捕捉 Ctrl+C 信号2，优雅退出
    signal(SIGTERM,Stop); // 捕捉 kill 命令15，优雅退出

    echoserver = new EchoServer(argv[1],atoi(argv[2]),30,0);
    echoserver->Start();
    return 0;
}
