#pragma once

#include <string>

struct InetAddr
{
    std::string m_ip;
    uint16_t m_port;

    InetAddr(std::string ip, uint16_t port) : m_ip(ip), m_port(port){}
};