#include <arpa/inet.h>
#include <unistd.h>
#include <cerrno>
#include <cstddef>
#include <cstdio>
#include <iostream>
#include <netinet/in.h>
#include <ostream>
#include <string>
#include <sys/socket.h>
#include <sys/epoll.h>
#include <fcntl.h>
int main(int argc, char const *argv[]) {
    int listenFd = socket(AF_INET, SOCK_STREAM, 0);
    if(listenFd < 0) {
        perror("socket");
        return -1;
    }

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr.s_addr);

    int re = bind(listenFd, (sockaddr*)&serverAddr, sizeof(serverAddr));
    if(re < 0) {
        perror("bind");
        return -1;
    }

    re = listen(listenFd, 128);
    if (re < 0) {
        perror("listen");
        return -1;
    }

    epoll_event epEvent, epEvents[1024];
    epEvent.events = EPOLLIN | EPOLLET;
    epEvent.data.fd = listenFd;

    int epFd = epoll_create(1);
    if (epFd < 0) {
        perror("create");
        return -1;
    }

    re = epoll_ctl(epFd, EPOLL_CTL_ADD, listenFd, &epEvent);
    if(re < 0) {
        perror("add listen");
        return -1;
    }
    while (true) {
        int n = epoll_wait(epFd, epEvents, 1024, -1);
        for (int i = 0; i < n; ++i) {
            if (epEvents[i].data.fd == listenFd) {
                sockaddr_in clientAddr;
                socklen_t clientAddrLen = sizeof(clientAddr);
                int connFd = accept(listenFd, (sockaddr*)&clientAddr, &clientAddrLen);
                if(connFd < 0) {
                    perror("accept");
                    break;
                }
                int flag = fcntl(connFd, F_GETFL);
                flag |= O_NONBLOCK;
                fcntl(connFd, F_SETFL, flag);

                epEvent.events = EPOLLIN | EPOLLET;
                epEvent.data.fd = connFd;
                re = epoll_ctl(epFd, EPOLL_CTL_ADD, connFd, &epEvent);
                if(re < 0) {
                    perror("add connfd");
                    break;
                }
                char clientIP[INET_ADDRSTRLEN];
                inet_ntop(AF_INET, &clientAddr.sin_addr, clientIP, INET_ADDRSTRLEN);
                
                std::string s = std::string("new connect from ") + clientIP + " : " + std::to_string(ntohs(clientAddr.sin_port));
                std::cout << s << std::endl;

            } else {
                while (true) {
                    int clientFD = epEvents[i].data.fd;
                    char buff[5];
                    int cnt = recv(clientFD, buff, sizeof(buff), 0);
                    if(cnt == 0) {
                        epoll_ctl(epFd, EPOLL_CTL_DEL, clientFD, NULL);
                        close(clientFD);
                        std::cout << "client closed connect" << std::endl;
                        break;
                    } else if(cnt > 0) {
                        std::cout.write(buff, cnt).write("\0", 1);
                        std::cout << std::endl;
                        send(clientFD, buff, cnt, 0);

                    } else {
                        if(errno == EAGAIN) {
                            std::cout << "数据读完了" << std::endl;
                            break;
                        } else {
                            perror("recv");
                            return -1;
                        }
                    }
                }

            }        
        }
    }
    epoll_ctl(epFd, EPOLL_CTL_DEL, listenFd, NULL);
    close(listenFd);
    return 0;
}
