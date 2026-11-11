#include "Command.hpp"

static void	sendPartmessages(Server &srv, Client &client, Channel *chan, const std::string &reason)
{
	std::string line = clientPrefix(client) + "PART " + chan->getName();
	if (!reason.empty())
		line += " :" + reason;
	sendToMembers(srv, chan, line);
}

static void	PartOne(Server &srv, Client &client, const std::string &channel, const std::string &reason)
{
	Channel	*chan = findMemberChannel(srv, client, channel);
	if (chan == NULL)
		return;
	int	fdclient = client.getFd();
	sendPartmessages(srv, client, chan, reason);
	removeMemberAndDeleteChannel(srv, chan, channel, fdclient);
}

void	cmdPart(Server &srv, Client &client, const Message &msg)
{
	if (!requireRegistered(srv, client))
		return;
	if (msg.params.empty())
	{
		srv.sendTo(client, numeric(client, "461", "PART"));
		return;
	}
	std::vector<std::string> channels = split(msg.params[0], ',');
	std::string reason;
	if (msg.params.size() > 1)
		reason = msg.params[1];
	for (size_t i = 0; i < channels.size(); i++)
	{
		if (channels[i].empty())
			continue;
		PartOne(srv, client, channels[i], reason);
	}
}
