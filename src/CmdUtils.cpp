#include "Command.hpp"

std::string	clientPrefix(const Client &client)
{
	return ":" + client.getNick() + "!" + client.getUser() + "@host ";
}

void	sendToMembers(Server &srv, Channel *chan, const std::string &message, int excludedFd)
{
	const std::set<int> &members = chan->getMembers();

	for (std::set<int>::const_iterator it = members.begin(); it != members.end(); it++)
	{
		if (*it == excludedFd)
			continue;
		Client *member = srv.findClient(*it);
		if (member)
			srv.sendTo(*member, message);
	}
}

void	removeMemberAndDeleteChannel(Server &srv, Channel *chan, const std::string &name, int fd)
{
	chan->removeMember(fd);
	if (chan->isEmpty())
		srv.deleteChannel(name);
}

Channel	*findMemberChannel(Server &srv, Client &client, const std::string &name)
{
	Channel *chan = srv.findChannel(name);

	if (chan == NULL)
	{
		srv.sendTo(client, numeric(client, "403", name));
		return NULL;
	}
	if (!chan->isMember(client.getFd()))
	{
		srv.sendTo(client, numeric(client, "442", name));
		return NULL;
	}
	return chan;
}

Client	*findClientOrError(Server &srv, Client &client, const std::string &nick)
{
	Client *target = srv.findClientByNick(nick);

	if (target == NULL)
	{
		srv.sendTo(client, numeric(client, "401", nick));
		return NULL;
	}
	return target;
}

bool	requireOperator(Server &srv, Client &client, Channel *chan)
{
	if (chan->isOperator(client.getFd()))
		return true;
	srv.sendTo(client, numeric(client, "482", chan->getName()));
	return false;
}

bool	requireRegistered(Server &srv, Client &client)
{
	if (client.isRegistered())
		return true;
	srv.sendTo(client, numeric(client, "451"));
	return false;
}

std::vector<std::string> split(const std::string &s, char sep)
{
	std::vector<std::string>	result;
	std::istringstream			iss(s);
	std::string					item;
	
	while(std::getline(iss, item, sep))
		result.push_back(item);
	return (result);
}
