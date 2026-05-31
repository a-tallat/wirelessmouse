#include "udp.h"
#include <stdexcept>
#include <unistd.h>
#include <cstring>
#include <iostream>

namespace UDP
{

    Server::Server(int port) : m_port(port)
    {
        m_sock = socket(AF_INET, SOCK_DGRAM, 0);
        if (m_sock < 0)
            throw std::runtime_error("Failed to create socket");

        m_addr.sin_family = AF_INET;
        m_addr.sin_port = htons(m_port);
        m_addr.sin_addr.s_addr = INADDR_ANY;
    }

    Server::~Server()
    {
        close_socket();
    }

    Server::Server(Server &&other) noexcept
        : m_port(other.m_port), m_sock(other.m_sock), m_addr(other.m_addr)
    {
        other.m_sock = -1;
    }

    Server &Server::operator=(Server &&other) noexcept
    {
        if (this != &other)
        {
            close_socket();
            m_port = other.m_port;
            m_sock = other.m_sock;
            m_addr = other.m_addr;
            other.m_sock = -1;
        }
        return *this;
    }

    void Server::close_socket()
    {
        if (m_sock >= 0)
        {
            close(m_sock);
            m_sock = -1;
        }
    }

    bool Server::bind()
    {
        if (::bind(m_sock, reinterpret_cast<sockaddr *>(&m_addr), sizeof(m_addr)) < 0)
        {
            perror("bind");
            return false;
        }
        std::cout << "UDP server listening on port " << m_port << '\n';
        return true;
    }

    ssize_t Server::recv(char *buffer, size_t buffer_size)
    {
        socklen_t client_len = sizeof(m_addr);
        ssize_t bytes = recvfrom(
            m_sock,
            buffer,
            buffer_size,
            0,
            (sockaddr *)&m_addr,
            &client_len);

        if (bytes < 0)
            throw std::runtime_error("recvfrom failed");

        return bytes;
    }

}
