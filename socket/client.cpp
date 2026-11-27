#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <cstring>
#include <cstdio>
#include <string>
#include <iostream>
int main(int argc, char const *argv[]) {
    
    int clientFd = socket(AF_INET, SOCK_STREAM, 0);
    if(clientFd < 0) {
        perror("socket failed");
        return -1;
    }

    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);    
    inet_pton(AF_INET, "127.0.0.1",&serverAddr.sin_addr);
    
    int re = connect(clientFd, (struct sockaddr*) &serverAddr, sizeof(serverAddr));
    if(re < 0) {
        perror("connect failed");
        return -1;
    }
    char buff[1024];
    int i = 0;
    while (true) {
        snprintf(buff, sizeof(buff), "Linux 第%d次发送\n", i++);
        ssize_t n = send(clientFd, buff, strlen(buff) + 1, 0);
        memset(buff, 0, sizeof(buff));
        n = recv(clientFd, buff, sizeof(buff), 0);
        if(n > 0) {
            std::cout << "server to client       ";
            std::cout.write(buff, n);
            std::cout .flush();
        } else if(n == 0) {
            std::cout << "server closed connection" << std::endl;
            break;
        } else {
            perror("recv failed");
            continue;
        }
        sleep(1);
    }
    close(clientFd);
  return 0;
}
