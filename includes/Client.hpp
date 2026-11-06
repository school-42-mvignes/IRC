#ifndef CLIENT_HPP
# define CLIENT_HPP

#include <string>
#include <iostream>
#include <unistd.h>

#define YES 1
#define NO 0

class   Client
{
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
    Client(int fd);
    ~Client();

    void addBuf(const char *str, size_t n);
    std::string &getBuf();

    void setNick(const std::string &nick);
    void setUser(const std::string &user);
    void setRealname(const std::string &realname);

    std::string getNick() const;
    std::string getUser() const;
	int getFd();
	void appendOut(const std::string &line);

	bool isBufferOutEmpty() const;
	void cutBufferOut(size_t bytes);
	const std::string &getBufferOut() const;

};

# endif