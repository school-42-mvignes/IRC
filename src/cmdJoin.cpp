#include "Command.hpp"
#include <sstream>
#include <cctype>
#include <iostream>
#include <vector>
#include <map>

static void	sendJoinmessages(Server &srv, Client &client, Channel *chan, const std::string &name)
{
//message pour tous
	std::string names;
	const std::set<int>	&members = chan->getMembers();
	std::string	prefix = ":" + client.getNick() + "!" + client.getUser() + "@host JOIN " + name + "\r\n";
	for (std::set<int>::const_iterator cit = members.begin(); cit != members.end(); ++cit) 
	{
		Client	*m = srv.findClient(*cit);
		if (!m)
			continue;
		srv.sendTo(*m, prefix);
		if (!names.empty())
			names += " ";
		if (chan->isOperator(*cit))
			names += "@";
		names += m->getNick();
	}
	if (chan->getTopic().empty())
		srv.sendTo(client, ":ircserv 331 " + client.getNick() + " " + name + " :No topic is set\r\n");
	else
		srv.sendTo(client, ":ircserv 332 " + client.getNick() + " " + name + " :" + chan->getTopic() + "\r\n");
	srv.sendTo(client, ":ircserv 353 " + client.getNick() + " = " + name + " :" + names + "\r\n");
	srv.sendTo(client, ":ircserv 366 " + client.getNick() + " " + name + " :End of /NAMES list\r\n");
}

static void	sendJoinError(Server &srv, Client &client, const std::string name, memberReturn result)
{
	switch (result)
	{
		case ALREADY_MEMBER:
			break;
		
		case CHANNEL_FULL:
			srv.sendTo(client, ":ircserv 471 " + client.getNick() + " " + name + " :Cannot join channel (+l)\r\n");
			break;

		case MEMBER_INVITE_ONLY:
			srv.sendTo(client, ":ircserv 473 " + client.getNick() + " " + name + " :Cannot join channel (+i)\r\n");
			break;

		case MEMBER_BAD_KEY:
			srv.sendTo(client, ":ircserv 475 " + client.getNick() + " " + name + " :Cannot join channel (+k)\r\n");
			break;

		default:
			break;
	}
}

static void	joinOne(Server &srv, Client &client, const std::string &name, std::string key)
{
	if (name.size() < 2 || name[0] != '#')
	{
		srv.sendTo(client, ":ircserv 403 " + client.getNick() + " " + name + " :No such channel\r\n");
		return ;
	}
	int	fdclient = client.getFd();
	Channel *chan = srv.findChannel(name);
	if (chan == NULL)
	{
		chan = srv.addChannel(name);
		chan->addMember(fdclient, key);
		chan->addOperator(fdclient);
	}
	else
	{
		memberReturn ret = chan->addMember(fdclient, key);
		if (ret != MEMBER_ADDED)
		{
			sendJoinError(srv, client, name, ret);
			return ;
		}
	}
	sendJoinmessages(srv, client, chan, name);
}

static std::vector<std::string> split(const std::string &s, char sep)
{
	std::vector<std::string>	result;
	std::istringstream			iss(s);
	std::string					item;
	
	while(std::getline(iss, item, sep))
		result.push_back(item);
	return (result);
}

void cmdJoin(Server &srv, Client &client, const Message &msg)
{
	//initial checks
	if (msg.params.empty())
	{
		srv.sendTo(client, ":ircserv 461 " + client.getNick() + " JOIN :Not enough parameters\r\n");
		return;
	}
/* 	if (!client.isRegistered())
	{
		srv.sendTo(client, ":ircserv 451 " + client.getNick() + " :You have not registered\r\n");
		return;
	} */

	std::vector<std::string> channels = split(msg.params[0], ',');
	std::vector<std::string> keys;
	if (msg.params.size() > 1)
		keys = split(msg.params[1], ',');
	for (size_t i = 0; i < channels.size(); i++)
	{
		if (channels[i].empty())
			continue;
		std::string key;
		if (i < keys.size())
			key = keys[i];
		joinOne(srv, client, channels[i], key);
	}
}