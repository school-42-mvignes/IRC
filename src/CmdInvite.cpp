/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CmdInvite.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maxcote <maxcote@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 16:47:14 by maxcote           #+#    #+#             */
/*   Updated: 2026/11/10 16:47:15 by maxcote          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Command.hpp"

void cmdInvite(Server &srv, Client &client, const Message &msg)
{
	if (!client.isRegistered())
	{
		srv.sendTo(client, numeric(client, "451"));
		return;
	}
	if (msg.params.size() < 2)
	{
		srv.sendTo(client, numeric(client, "461", "INVITE"));
		return;
	}
	const std::string	&channel = msg.params[1];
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
	const std::string	&targetNick = msg.params[0];
	Client *target = srv.findClientByNick(targetNick);
	if (target == NULL)
	{
		srv.sendTo(client, numeric(client, "401", targetNick));
		return ;
	}
	int	fdtarget = target->getFd();
	if (chan->isMember(fdtarget))
	{
		srv.sendTo(client, numeric(client, "443", targetNick + " " + channel));
		return ;
	}
	chan->addInvited(fdtarget);
	srv.sendTo(*target, ":" + client.getNick() + "!" + client.getUser() + "@host INVITE " + targetNick  + " " + chan->getName());
	srv.sendTo(client, numeric(client, "341", targetNick + " " + channel));
}
