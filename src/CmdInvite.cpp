#include "Command.hpp"

void cmdInvite(Server &srv, Client &client, const Message &msg)
{
	if (!requireRegistered(srv, client))
		return;
	if (msg.params.size() < 2)
	{
		srv.sendTo(client, numeric(client, "461", "INVITE"));
		return;
	}
	const std::string	&channel = msg.params[1];
	Channel	*chan = findMemberChannel(srv, client, channel);
	if (chan == NULL || !requireOperator(srv, client, chan))
		return;
	const std::string	&targetNick = msg.params[0];
	Client *target = findClientOrError(srv, client, targetNick);
	if (target == NULL)
		return ;
	int	fdtarget = target->getFd();
	if (chan->isMember(fdtarget))
	{
		srv.sendTo(client, numeric(client, "443", targetNick + " " + channel));
		return ;
	}
	chan->addInvited(fdtarget);
	srv.sendTo(*target, clientPrefix(client) + "INVITE " + targetNick  + " " + chan->getName());
	srv.sendTo(client, numeric(client, "341", targetNick + " " + channel));
}
