#include "Server.hpp"

server::server(int port, const std::string &password) : _port(port), _password(password), _serverfd(-1) {}

server::~server()
{
	if (_serverfd != -1)
		close(_serverfd);
}

bool	server::parsePort(const char *str, int &port)
{
	if (!str || !*str)
		return (false);
	int count = 0;
	for (size_t i = 0; str[i]; i++)
	{
		if (!isdigit(str[i]))
			return (false);
		count = count * 10 + (str[i] - '0');
		if (count > 65535)
			return (false);
	}
	if (count < 1024)
		return (false);
	port = count;
	return (true);
}

bool	server::init()
{
	_serverfd = socket(AF_INET, SOCK_STREAM, 0);
	if (_serverfd == -1) 
	{
		std::cerr << "Error: socket()\n";
		return (false);
	}
	int	opt = 1;
	if (setsockopt(_serverfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1)
	{
		std::cerr << "Error: setsockopt()\n";
		return (false);
	}
	sockaddr_in	addr;
	std::memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = htonl(INADDR_ANY);
	addr.sin_port = htons(_port);
	if (bind(_serverfd, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) == -1)
	{
		std::cerr << "Error: bind()\n";
		return (false);
	}
	if (listen(_serverfd, SOMAXCONN) == -1) 
	{
		std::cerr << "Error: listen()\n";
		return (false);
	}
	return (true);
}

void	server::run()
{
	sockaddr_in clientAddr;
	socklen_t	len = sizeof(clientAddr);

	int clientfd = accept(_serverfd, reinterpret_cast<sockaddr *> (&clientAddr), &len);
	if (clientfd == -1)
	{
		std::cerr << "Error: accept()\n";
		return;
	}
	std::cout << "Client connected!\n";
	char buf[512];
	std::string	buffer;
	while (true) {
		ssize_t n = recv(clientfd, buf, sizeof(buf), 0);
		if (n <= 0)
			break;
		buffer.append(buf, n);
		std::cout << "[";
		std::cout.write(buf, n);
		std::cout << "]\n";
	}
	std::cout << "Client disconnected\n";
	close(clientfd);
}