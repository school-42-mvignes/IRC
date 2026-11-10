/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CmdPart.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maxcote <maxcote@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 16:47:56 by maxcote           #+#    #+#             */
/*   Updated: 2026/11/10 16:47:57 by maxcote          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Command.hpp"

static void	sendPartmessages(Server &srv, Client &client, Channel *chan, const std::string &reason)
{
	std::string line = ":" + client.getNick() + "!" + client.getUser() + "@host PART " + chan->getName();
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

static void	PartOne(Server &srv, Client &client, const std::string &channel, const std::string &reason)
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
	sendPartmessages(srv, client, chan, reason);
	chan->removeMember(fdclient);
	if (chan->isEmpty())
		srv.deleteChannel(channel);
}

void	cmdPart(Server &srv, Client &client, const Message &msg)
{
	if (!client.isRegistered())
	{
		srv.sendTo(client, numeric(client, "451"));
		return;
	}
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
