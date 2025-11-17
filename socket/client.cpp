#pragma once
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>
#include <string>
#include <cstring>
#include <stdexcept>
#include "inetaddr.cpp"
#include <stdexcept>


class TcpClient {
public:
    TcpClient(InetAddr serverAddr) : m_serverAddr(serverAddr), m_clientFd(-1) {}

    void Connect() {
        m_clientFd = socket(AF_INET, SOCK_STREAM, 0);
        if (m_clientFd == -1) {
            throw std::runtime_error("socket create failed");
        }

        sockaddr_in serverAddr;
        memset(&serverAddr, 0, sizeof(serverAddr));
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(m_serverAddr.m_port);
        serverAddr.sin_addr.s_addr = inet_addr(m_serverAddr.m_ip.c_str());

        if (-1 == connect(m_clientFd, (sockaddr*)&serverAddr, sizeof(serverAddr))) {
            perror("connect failed"); // 打印具体错误原因
            throw std::runtime_error("socket connect failed");
        }

        std::cout << "Successfully connected to server " << m_serverAddr.m_ip << ":" << m_serverAddr.m_port << std::endl;
    }

    void Start() {
        std::string line;
        char buffer[1024];

        while (true) {
            std::cout << "> ";
            std::cout.flush(); // 确保提示符立即显示

            if (!std::getline(std::cin, line)) {
                std::cout << "\nEOF detected, closing connection." << std::endl;
                break;
            }

            if (line.empty()) { // 处理用户只敲回车的情况
                continue;
            }

            if (line == "exit" || line == "quit") {
                break;
            }

            // 在发送的数据末尾加上换行符，有些服务器实现可能需要
            // line += "\n"; 

            ssize_t send_bytes = send(m_clientFd, line.c_str(), line.length(), 0);
            if (send_bytes == -1) {
                perror("send");
                break;
            }

            ssize_t recv_bytes = recv(m_clientFd, buffer, sizeof(buffer) - 1, 0);
            if (recv_bytes < 0) {
                perror("recv");
                break;
            } else if (recv_bytes == 0) {
                std::cout << "\nServer has closed the connection." << std::endl;
                break;
            }
            
            // 手动添加字符串结束符
            buffer[recv_bytes] = '\0';
            
            std::cout << "Echo: " << buffer << std::endl;
        }
    }

    ~TcpClient() {
        if (m_clientFd != -1) {
            close(m_clientFd);
            std::cout << "Connection closed." << std::endl;
        }
    }

private:
    InetAddr m_serverAddr;
    int m_clientFd;
};
