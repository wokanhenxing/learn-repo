#include <arpa/inet.h>
#include <cstdio>
#include <unistd.h>
#include <iostream>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>
int main(int argc, char const *argv[]) {
    int clientFd = socket(AF_INET, SOCK_STREAM, 0);
    if (clientFd < 0) {
        perror("socket");
        return -1;
    }

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

    int re = connect(clientFd, (sockaddr*)&serverAddr, sizeof(serverAddr));
    if(re < 0) {
        perror("connect");
        return -1;
    }
    while (true) {
        std::string s;
        std::getline(std::cin, s);
        int n = send(clientFd, s.c_str(), s.size(), 0); 
        if (n < 0) {
            perror("send");
            return -1;
        }
        int t = (n + 4) / 5;
        while (t--) {
            char buff[1024];
            n = recv(clientFd, buff, sizeof(buff), 0);
            if (n > 0) {
                std::cout.write(buff, n) << std::endl;
            } else if (n == 0) {
                std::cout << "server closed connect" << std::endl;
                break;
            } else {
                break;
            }
        }
    }
    close(clientFd);
    return 0;
}
