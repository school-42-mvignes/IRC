#include "Client.hpp"

Client::Client (int fd) : _fd(fd) {
    std::cout << "Client connected, fd: " << fd << std::endl;
}

Client::~Client() {
    std::cout << "Client disconnected\n";
    close(_fd);
}