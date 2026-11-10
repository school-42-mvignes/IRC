/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CmdJoin.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maxcote <maxcote@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 16:47:22 by maxcote           #+#    #+#             */
/*   Updated: 2026/11/10 16:47:24 by maxcote          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Command.hpp"

static void	sendJoinmessages(Server &srv, Client &client, Channel *chan, const std::string &name)
{
	std::string names;
	const std::set<int>	&members = chan->getMembers();
	std::string	prefix = ":" + client.getNick() + "!" + client.getUser() + "@host JOIN " + name;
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
		srv.sendTo(client, numeric(client, "331", name));
	else
		srv.sendTo(client, numeric(client, "332", name, chan->getTopic()));
	srv.sendTo(client, numeric(client, "353", "= " + name, names));
	srv.sendTo(client, numeric(client, "366", name));
}

static void	sendJoinError(Server &srv, Client &client, const std::string &name, memberReturn result)
{
	switch (result)
	{
		case ALREADY_MEMBER:
			break;
		
		case CHANNEL_FULL:
			srv.sendTo(client, numeric(client, "471", name));
			break;

		case MEMBER_INVITE_ONLY:
			srv.sendTo(client, numeric(client, "473", name));
			break;

		case MEMBER_BAD_KEY:
			srv.sendTo(client, numeric(client, "475", name));
			break;

		default:
			break;
	}
}

static void	joinOne(Server &srv, Client &client, const std::string &name, std::string key)
{
	if (name.size() < 2 || name[0] != '#')
	{
		srv.sendTo(client, numeric(client, "403", name));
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

void cmdJoin(Server &srv, Client &client, const Message &msg)
{
	if (!client.isRegistered())
	{
		srv.sendTo(client, numeric(client, "451"));
		return;
	}
	if (msg.params.empty())
	{
		srv.sendTo(client, numeric(client, "461", "JOIN"));
		return;
	}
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
