#include "Client.hpp"

Client::Client (int fd) : _fd(fd) {
    std::cout << "Client connected, fd: " << fd << std::endl;
}

Client::~Client() {
    std::cout << "Client disconnected\n";
    close(_fd);
}

void    Client::addBuf(const char *str, size_t n)
{
    _bufferin.append(str, n);
}