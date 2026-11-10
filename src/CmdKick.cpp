/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CmdKick.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maxcote <maxcote@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 16:47:31 by maxcote           #+#    #+#             */
/*   Updated: 2026/11/10 16:47:35 by maxcote          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Command.hpp"

static void	sendKickmessages(Server &srv, Client &client, Channel *chan, const std::string &targetNick, const std::string &reason)
{
	std::string line = ":" + client.getNick() + "!" + client.getUser() + "@host KICK " + chan->getName() + " " + targetNick;
	if (!reason.empty())
		line += " :" + reason;
	const std::set<int>	&members = chan->getMembers();
	for (std::set<int>::const_iterator cit = members.begin(); cit != members.end(); ++cit) 
	{
		Client	*m = srv.findClient(*cit);
		if (!m)
			continue;
		srv.sendTo(*m, line);
	}
}

static void	KickOne(Server &srv, Client &client, const std::string &channel, const std::string &targetNick, const std::string &reason)
{
	Channel	*chan = srv.findChannel(channel);
	if (chan == NULL)
	{
		srv.sendTo(client, numeric(client, "403", channel));
		return ;
	}
	int	fdclient = client.getFd();
	if (!chan->isMember(fdclient))
	{
		srv.sendTo(client, numeric(client, "442", channel));
		return ;
	}
	if (!chan->isOperator(fdclient))
	{
		srv.sendTo(client, numeric(client, "482", channel));
		return ;
	}
	Client *target = srv.findClientByNick(targetNick);
	if (target == NULL)
	{
		srv.sendTo(client, numeric(client, "401", targetNick));
		return ;
	}
	int	fdtarget = target->getFd();
	if (!chan->isMember(fdtarget))
	{
		srv.sendTo(client, numeric(client, "441", targetNick + " " + channel));
		return ;
	}
	sendKickmessages(srv, client, chan, targetNick, reason);
	chan->removeMember(fdtarget);
	if (chan->isEmpty())
		srv.deleteChannel(channel);
}

void	cmdKick(Server &srv, Client &client, const Message &msg)
{
	if (!client.isRegistered())
	{
		srv.sendTo(client, numeric(client, "451"));
		return;
	}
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
