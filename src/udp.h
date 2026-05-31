#pragma once

#include <arpa/inet.h>
#include <cstdint>
#include <vector>
#include <string>

namespace UDP
{

    class Server
    {
        int m_port;
        int m_sock = -1;
        sockaddr_in m_addr{};

        void close_socket();

    public:
        explicit Server(int port);
        ~Server();

        Server(const Server &) = delete;
        Server &operator=(const Server &) = delete;
        Server(Server &&other) noexcept;
        Server &operator=(Server &&other) noexcept;

        bool bind();
        ssize_t recv(char *buffer, size_t buffer_size);
    };
}