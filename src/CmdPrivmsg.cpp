/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CmdPrivmsg.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maxcote <maxcote@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 16:48:03 by maxcote           #+#    #+#             */
/*   Updated: 2026/11/10 16:48:05 by maxcote          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Command.hpp"


static void sendChannelMessage(Server &srv, Client &client, const std::string &channelName, const std::string &message)
{
	Channel *chan = srv.findChannel(channelName);

	if (!chan)
	{
		srv.sendTo(client, numeric(client, "403", channelName));
		return;
	}

	if (!chan->isMember(client.getFd()))
	{
		srv.sendTo(client, numeric(client, "404", channelName));
		return;
	}

	std::string line = ":" + client.getNick() + "!" + client.getUser() + "@host PRIVMSG " + channelName + " :" + message;

	const std::set<int> &members = chan->getMembers();

	for (std::set<int>::const_iterator it = members.begin(); it != members.end(); it++)
	{
		if (*it == client.getFd())
			continue;

		Client *target = srv.findClient(*it);
		if (target)
			srv.sendTo(*target, line);
	}
}

static void sendPrivateMessage(Server &srv, Client &client, const std::string &targetNick, const std::string &message)
{
	Client *target = srv.findClientByNick(targetNick);

	if (!target)
	{
		srv.sendTo(client, numeric(client, "401", targetNick));
		return;
	}

	std::string line = ":" + client.getNick() + "!" + client.getUser() + "@host PRIVMSG " + targetNick + " :" + message;

	srv.sendTo(*target, line);
}

void cmdPrivmsg(Server &srv, Client &client, const Message &msg)
{
	if (msg.params.empty())
	{
		srv.sendTo(client, numeric(client, "411", "", "No recipient given (PRIVMSG)"));
		return;
	}

	if (msg.params.size() < 2 || msg.params[1].empty())
	{
		srv.sendTo(client, numeric(client, "412", "", "No text to send"));
		return;
	}

	std::vector<std::string> targets = split(msg.params[0], ',');
	const std::string &message = msg.params[1];

	for (size_t i = 0; i < targets.size(); i++)
	{
		if (targets[i].empty())
			continue;
		if (targets[i][0] == '#')
			sendChannelMessage(srv, client, targets[i], message);
		else
			sendPrivateMessage(srv, client, targets[i], message);
	}
}
