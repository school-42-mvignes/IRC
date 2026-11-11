#include "Command.hpp"

static void	sendKickmessages(Server &srv, Client &client, Channel *chan, const std::string &targetNick, const std::string &reason)
{
	std::string line = clientPrefix(client) + "KICK " + chan->getName() + " " + targetNick;
	if (!reason.empty())
		line += " :" + reason;
	sendToMembers(srv, chan, line);
}

static void	KickOne(Server &srv, Client &client, const std::string &channel, const std::string &targetNick, const std::string &reason)
{
	Channel	*chan = findMemberChannel(srv, client, channel);
	if (chan == NULL || !requireOperator(srv, client, chan))
		return;
	Client *target = findClientOrError(srv, client, targetNick);
	if (target == NULL)
		return ;
	int	fdtarget = target->getFd();
	if (!chan->isMember(fdtarget))
	{
		srv.sendTo(client, numeric(client, "441", targetNick + " " + channel));
		return ;
	}
	sendKickmessages(srv, client, chan, targetNick, reason);
	removeMemberAndDeleteChannel(srv, chan, channel, fdtarget);
}

void	cmdKick(Server &srv, Client &client, const Message &msg)
{
	if (!requireRegistered(srv, client))
		return;
	if (msg.params.size() < 2)
	{
		srv.sendTo(client, numeric(client, "461", "KICK"));
		return;
	}
	std::vector<std::string> channels = split(msg.params[0], ',');
	std::vector<std::string> targets = split(msg.params[1], ',');
	if (targets.size() != channels.size())
	{
		srv.sendTo(client, numeric(client, "461", "KICK"));
		return;
	}
	std::string	reason;
	if (msg.params.size() > 2)
		reason = msg.params[2];

	for (size_t i = 0; i < channels.size(); i++)
	{
		if (channels[i].empty())
			continue;
		KickOne(srv, client, channels[i], targets[i], reason);
	}
}
