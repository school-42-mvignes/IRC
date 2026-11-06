#include "Command.hpp"
#include <sstream>
#include <cctype>
#include <iostream>
#include <vector>
#include <map>

void cmdJoin(Server &srv, Client &client, const Message &msg)
{
	if (msg.params.empty())
	{
		srv.sendTo(client, ":ircserv 461 " + client.getNick() + " JOIN :Not enough parameters\r\n");
		return;
	}
	(void)client;
	(void)srv;
	std::cout << "dans JOIN" << std::endl;
}