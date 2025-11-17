#pragma once

#include <sys/socket.h>
#include <string>
#include <stdexcept>
#include <netinet/in.h>
#include <cstring>
#include <arpa/inet.h>
#include <iostream>
#include <unistd.h>
#include "inetaddr.cpp"



class TcpServer{
public:
    TcpServer(InetAddr addr):m_addr(addr), m_serverFd(-1){
        
    }

    void Start() {
    // --- 初始化部分 ---
    m_serverFd = socket(AF_INET, SOCK_STREAM, 0);
    if (m_serverFd == -1) {
        throw std::runtime_error("socket create failed.");
    }

    sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(m_addr.m_port);
    // 使用 INADDR_ANY 可以监听所有网卡，通常服务器会这么做
    // 如果只想监听本地回环地址，用 inet_addr("127.0.0.1") 也可以
    serverAddr.sin_addr.s_addr = inet_addr(m_addr.m_ip.c_str()); 

    if (-1 == bind(m_serverFd, (sockaddr*)&serverAddr, sizeof(serverAddr))) {
        throw std::runtime_error("socket bind address failed.");
    }

    if (-1 == listen(m_serverFd, 5)) {
        throw std::runtime_error("socket listen failed.");
    }

    std::cout << "Server listening on port " << m_addr.m_port << "..." << std::endl;

    // --- 主循环部分 ---
    while (true) {
        sockaddr_in clientAddr;
        socklen_t clientAddrLen = sizeof(clientAddr);
        
        // 阻塞等待客户端连接
        int clientFd = accept(m_serverFd, (sockaddr*)&clientAddr, &clientAddrLen);
        if (clientFd == -1) {
            // 这里不应该 throw，因为 accept 失败不代表整个服务器要挂掉
            // 可能是临时的错误，记录日志后继续等待下一个连接
            perror("accept"); 
            continue; 
        }

        // 打印客户端信息
        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &clientAddr.sin_addr, client_ip, INET_ADDRSTRLEN);
        std::cout << "Accepted connection from " << client_ip 
                  << ":" << ntohs(clientAddr.sin_port) << " on fd " << clientFd << std::endl;

        // --- 处理单个客户端的 "回显" 循环 ---
        char buffer[1024];
        ssize_t read_bytes;

        // read() 返回值:
        // > 0: 成功读取的字节数
        // = 0: 客户端关闭了连接 (EOF)
        // < 0: 发生错误
        while ((read_bytes = read(clientFd, buffer, sizeof(buffer))) > 0) {
            // 将收到的数据原样写回
            ssize_t write_bytes = write(clientFd, buffer, read_bytes);
            if (write_bytes == -1) {
                perror("write");
                break; // 写入失败，也跳出循环
            }
        }
        
        if (read_bytes == 0) {
            std::cout << "Client on fd " << clientFd << " disconnected." << std::endl;
        } else if (read_bytes == -1) {
            perror("read");
        }

        // --- 资源清理 ---
        close(clientFd); // 非常重要！关闭与客户端的连接
        std::cout << "Closed connection on fd " << clientFd << std::endl;
    }
}

    ~TcpServer(){
        close(m_serverFd);
    }


private:
    InetAddr m_addr;
    int m_serverFd;
};