#ifndef SERVER_HPP
# define SERVER_HPP

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <signal.h>
#include <fcntl.h>
#include <netdb.h>
#include <poll.h>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>

class	server
{
private:
	int			_port;
	std::string	_password;
	int			_serverfd;

	server(const server &);
	server	&operator=(const server &);
public:
	server(int port, const std::string &password);
	~server();

	static bool	parsePort(const char *str, int &port);
	bool	init();
	void	run();
};

# endif