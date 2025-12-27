#pragma once
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>
#include <fcntl.h>
#include <utility>
#include <string>
#include <format>
#include "result.hpp"

class Socket {
private:
    int listenfd = -1;

    explicit Socket(int f) : listenfd(f) {}

public:
    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;

    Socket(Socket&& other) noexcept : listenfd(other.listenfd) {
        other.listenfd = -1;
    }
    
    Socket& operator=(Socket&& other) noexcept {
        if (this != &other) {
            if (listenfd != -1) ::close(listenfd);
            listenfd = other.listenfd;
            other.listenfd = -1;
        }
        return *this;
    }

    ~Socket() {
        if (listenfd != -1) ::close(listenfd);
    }

    [[nodiscard]] int descriptor() const { return listenfd; }

    [[nodiscard]] static Result<Socket> listen(const std::string& port) {
        struct addrinfo hints{}, *addresses = nullptr, *p = nullptr;
        int listenfd, optval = 1;
        
        /* Get list of potential server addresses */
        hints.ai_socktype = SOCK_STREAM;                // Accept connections
        hints.ai_flags = AI_PASSIVE | AI_ADDRCONFIG;    // ... on any IP address
        hints.ai_flags |= AI_NUMERICSERV;               // ... using any port number
        int rc = getaddrinfo(nullptr, port.c_str(), &hints, &addresses);

        if (rc != 0) {
            // TODO: Check if gai_strerror(rc) should be used here
            return std::make_error_code(std::errc::address_not_available);
        }

        /* Walk list of server addresses for one that successfully binds */
        for (p = addresses; p; p = p->ai_next) {

            /* Create socket descriptor */
            if ((listenfd = ::socket(p->ai_family, p->ai_socktype, p->ai_protocol)) < 0)
                continue;    // Socket failed, continue trying

            /* 
            * Configure server to immediately begin accepting connect() requests (SO_REUSEADDR)
            * - Default for a restarted server is to deny requests for ~30 seconds
            * - This eliminates "Address already in use" error from bind()
            */
            setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR, 
                    (const void *)&optval, sizeof(int));

            /* Bind socket descriptor to server address */
            if (::bind(listenfd, p->ai_addr, p->ai_addrlen) == 0)
                break;      // Socket succeeded :D

            ::close(listenfd);
        }

        /* Clean up */
        freeaddrinfo(addresses);
        if (listenfd < 0) return std::error_code(errno, std::system_category());  // No address worked

        /* Set socket to listen for connection requests */
        if (::listen(listenfd, SOMAXCONN) < 0) {
            int err = errno;
            ::close(listenfd);
            return std::error_code(err, std::system_category());
        }

        return Socket(listenfd);
    }

    [[nodiscard]] Result<Socket> accept() {
        struct sockaddr_storage clientaddr;
        socklen_t clientlen = sizeof(clientaddr);
        
        int connectfd = ::accept(listenfd, (struct sockaddr*)&clientaddr, &clientlen);
        if (connectfd < 0) {
            return std::error_code(errno, std::system_category());
        }
        
        return Socket(connectfd);
    }
};