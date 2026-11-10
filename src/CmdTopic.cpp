/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CmdTopic.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maxcote <maxcote@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 16:48:18 by maxcote           #+#    #+#             */
/*   Updated: 2026/11/10 16:48:20 by maxcote          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Command.hpp"

static void	changetopic(Server &srv, Client &client, Channel *chan, const std::string &topic)
{
	if (chan->getModet() && !chan->isOperator(client.getFd()))
	{
		srv.sendTo(client, numeric(client, "482"));
		return;
	}
	chan->setTopic(topic);
	std::string line = ":" + client.getNick() + "!" + client.getUser() + "@host TOPIC " + chan->getName() + " :" + topic;
	const std::set<int>	&members = chan->getMembers();
	for (std::set<int>::const_iterator cit = members.begin(); cit != members.end(); ++cit) 
	{
		Client	*m = srv.findClient(*cit);
		if (!m)
			continue;
		srv.sendTo(*m, line);
	}
}

void	cmdTopic(Server &srv, Client &client, const Message &msg)
{
	if (!client.isRegistered())
	{
		srv.sendTo(client, numeric(client, "451"));
		return;
	}
	if (msg.params.empty())
	{
		srv.sendTo(client, numeric(client, "461", "TOPIC"));
		return;
	}
	std::string channel = msg.params[0];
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
	if (msg.params.size() == 1)
	{
		std::string topic = chan->getTopic();
		if (topic.empty())
			srv.sendTo(client, numeric(client, "331", channel));
		else
			srv.sendTo(client, numeric(client, "332", channel, topic));
	}
	else
		changetopic(srv, client, chan, msg.params[1]);

}
