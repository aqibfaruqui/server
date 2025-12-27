#pragma once
#include <iostream>
#include <functional>
#include "socket.hpp"

class Server {
private:
    Socket socket;

    explicit Server(Socket&& s) : socket(std::move(s)) {}

public:
    [[nodiscard]] static Result<Server> create(const std::string& port) {
        auto result = Socket::listen(port);
        if (!result) {
            return result.error();
        }
        return Server(std::move(result.value()));
    }

    /*                      Main Server Loop
     * Takes a handler function: void handle_request(Socket client) */
    template <typename Handler>
    void run(Handler handler) {
        std::cout << "Server listening on port..." << std::endl;
        
        while (true) {
            auto client_r = socket.accept();
            
            if (!client_r) {
                std::cerr << "Accept failed: " << client_r.error().message() << std::endl;
                continue; 
            }

            Socket client = std::move(client_r.value());
            
            /* TODO: pass ownership of socket to thread pool instead of handler */
            handler(std::move(client));
        }
    }
};