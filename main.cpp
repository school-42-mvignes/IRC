#include "Server.hpp"

static bool	args_check(int ac, char **av, int &port)
{
	if (ac != 3)
	{
		std::cerr << "Error: executable must be run as follows: ./ircserv <port> <password>" << std::endl;
		return (false);
	}
	if (!server::parsePort(av[1], port))
	{
		std::cerr << "Error: port must be a number between 1024 and 65535." << std::endl;
		return (false);
	}
	if (!av[2][0])
	{
		std::cerr << "Error: password must not be empty." << std::endl;
		return (false);
	}
	return (true);
}

int	main(int ac, char **av)
{
	int	port;

	if (!args_check(ac, av, port))
		return (1);
	server	Server(port, av[2]);
	if (!Server.init())
		return (1);
	Server.run();
	return (0);
}