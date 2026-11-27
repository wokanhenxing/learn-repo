#include <algorithm>
#include <iostream>
#include <netinet/in.h>
#include <string>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <cstdio>
#include <thread>
#include <vector>
#include <utility>
#include <mutex>
void worker(int connFd, std::string s) {
    int i = 0;
    while(true) {
        char buff[1024];
        ssize_t n;
        n = recv(connFd, buff, sizeof(buff), 0);
        if(n > 0) {
             std::cout << s << " client to server    ";
             std::cout.write(buff, n);
             std::cout.flush();
             send(connFd, buff, n, 0);
        }else if(n == 0) {
             std::cout << "Client closed connection" << std::endl;
             break;
        } else {
             perror("recv failed");
             break;
        }
     }
     close(connFd);
}
int main(int argc, char const *argv[]) {
    int listenFd = socket(AF_INET, SOCK_STREAM, 0);
    if(listenFd < 0) {
        perror("socket failed");
        return -1;
    }

    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    
    int re = bind(listenFd, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    if(re < 0) {
        perror("bind failed");
        return -1;
    }

    re = listen(listenFd, 128);
    if(re < 0) {
        perror("listen failed");
        return -1;
    }
    fd_set rdset;
    FD_ZERO(&rdset);
    FD_SET(listenFd, &rdset);
    int mxfd = listenFd;
    while (true) {
        fd_set tmp = rdset;
        re = select(mxfd + 1, &tmp, NULL, NULL, NULL);
        if(re < 0) {
            perror("select failed");
            break;
        }
        if(FD_ISSET(listenFd, &tmp)) {
            struct sockaddr_in clientAddr;
            socklen_t clientAddrLen = sizeof(clientAddr);
            int connFd = accept(listenFd, (struct sockaddr*)&clientAddr, &clientAddrLen);
            if (connFd < 0) {
                perror("connect failed");
                continue;
            }
            mxfd = std::max(mxfd, connFd);
            FD_SET(connFd, &rdset);
            char clientIP[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &clientAddr.sin_addr, clientIP, INET_ADDRSTRLEN);
            std::string addr = std::string(clientIP) + " : " + std::to_string(ntohs(clientAddr.sin_port));
            std::cout << "client address  " << addr << std::endl;
        }
        for(int i = 0; i <= mxfd; i++) {
            if(i != listenFd && FD_ISSET(i, &tmp)) {
                char buff[1024];
                ssize_t n;
                n = recv(i, buff, sizeof(buff), 0);
                if(n > 0) {
                     std::cout << " client to server    ";
                     std::cout.write(buff, n);
                     std::cout.flush();
                     send(i, buff, n, 0);
                }else if(n == 0) {
                     std::cout << "Client closed connection" << std::endl;
                     close(i);
                     FD_CLR(i, &rdset);
                } else {
                     perror("recv failed");
                }
            }
        }
    }
    close(listenFd);

    return 0;
}
