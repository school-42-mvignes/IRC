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
	if (!client.isRegistered())
	{
		srv.sendTo(client, ":ircserv 451 " + client.getNick() + " :You have not registered\r\n");
		return;
	}
	const std::string &name = msg.params[0];
	if (name.size() < 2 || name[0] != '#')
	{
		srv.sendTo(client, ":ircserv 403 " + client.getNick() + " " + name + " :No such channel\r\n");
		return;
	}
	std::string	key; // A PREVOIR MDP
	if (msg.params.size() > 1)
		key = msg.params[1];
	Channel *chan = srv.findChannel(msg.params[0]);

	if (chan == NULL)
	{
		chan = srv.addChannel(msg.params[0]);
		chan->addMember(client.getFd(), key);
		chan->addOperator(client.getFd());
	}
	else
	{
		memberReturn result = chan->addMember(client.getFd(), key);
		switch (result)
		{
			case MEMBER_ADDED:
				break ;
			
			case ALREADY_MEMBER:
				srv.sendTo(client, ":ircserv 443 " + client.getNick() + " " + name + " :is already on channel\r\n");
				return ;
			
			case CHANNEL_FULL:
				srv.sendTo(client, ":ircserv 471 " + client.getNick() + " " + name + " :Cannot join channel (+l)\r\n");
				return ;

			case MEMBER_INVITE_ONLY:
				srv.sendTo(client, ":ircserv 473 " + client.getNick() + " " + name + " :Cannot join channel (+i)\r\n");
				return ;

			case MEMBER_BAD_KEY:
				srv.sendTo(client, ":ircserv 475 " + client.getNick() + " " + name + " :Cannot join channel (+k)\r\n");
				return ;

			default:
				return ;
		}
	}
}