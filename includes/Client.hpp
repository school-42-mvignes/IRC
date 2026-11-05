#ifndef CLIENT_HPP
# define CLIENT_HPP

#include <string>
#include <iostream>

class   Client {
private:
    int _fd;
    std::string _nick;
    std::string _user;
    std::string _realname;
    std::string _bufferin;
    std::string _bufferout;
    int        _authstate;

    Client(const Client &);
    Client  &operator=(const Client &);

public:
    Client (int fd);
    ~Client();
} ;

# endif