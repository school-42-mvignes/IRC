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
#include <map>
#include <vector>

#include "Client.hpp"

class	Server
{
private:
	int			_port;
	std::string	_password;
	int			_serverfd;

	std::map<int, Client *>	_clients;
	std::vector<pollfd>		_pollfds;

	Server(const Server &);
	Server	&operator=(const Server &);
public:
	Server(int port, const std::string &password);
	~Server();

	static bool	parsePort(const char *str, int &port);
	bool	init();
	void	run();
	void	removeClient(int fd);
	bool	readClient(int fd);
	void	acceptClient();
};

# endif