#include "Command.hpp"

void	cmdKick(Server &srv, Client &client, const Message &msg)
{
	if (msg.params.size() < 2)
	{
		srv.sendTo(client, ":ircserv 461 " + client.getNick() + " JOIN :Not enough parameters\r\n");
		return;
	}
	/* 	if (!client.isRegistered())
	{
		srv.sendTo(client, ":ircserv 451 " + client.getNick() + " :You have not registered\r\n");
		return;
	} */
	if (srv.findChannel(msg.params[0]) == NULL)
	{
		srv.sendTo(client, ":ircserv 403 " + client.getNick() + " JOIN :Not enough parameters\r\n");
		return;
	}

	(void)client;
	(void)srv;
	std::cout << "dans KICK" << std::endl;
}