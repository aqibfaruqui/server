#include <iostream>
#include <cstdlib>
#include "server.hpp"

void handle_request(Socket client) {
    // TODO: complete function, currently prints fd to prove it works
    std::cout << "Handling request on FD: " << client.descriptor() << std::endl;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <port>" << std::endl;
        return EXIT_FAILURE;
    }

    std::string port = argv[1];

    auto server_r = Server::create(port);

    if (!server_r) {
        std::cerr << "Failed to start server: " 
                  << server_r.error().message() << std::endl;
        return EXIT_FAILURE;
    }

    auto& server = server_r.value();

    server.run([](Socket client) {
        handle_request(std::move(client));
    });

    return EXIT_SUCCESS;
}