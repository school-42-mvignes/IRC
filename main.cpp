#include "includes/IRC.hpp"

bool	args_check(int ac, char **av)
{
	if (ac != 3)
	{
		std::cerr << "Error: expected usage his ./ircserv <port> <password>" << std::endl;
		return false;
	}
	long port = std::strtol(av[1], NULL, 10);
	for (int i = 0; av[1][i]; i++)
	{
		if ((port < 1024 || port > 65535) || std::isdigit(av[1][i]) == false)
		{
			std::cerr << "Error: port must be a number between 1024 and 65535." << std::endl;
			return false;
		}
	}
	return true;
}


int main(int ac, char **av)
{
	if (args_check(ac, av) == false) // premier jet a voir si c similaire a IRSSI
		return 1;

}