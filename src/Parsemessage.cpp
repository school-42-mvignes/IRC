/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Parsemessage.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maxcote <maxcote@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 16:48:25 by maxcote           #+#    #+#             */
/*   Updated: 2026/11/10 16:48:27 by maxcote          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Command.hpp"

bool parseMessage(const std::string &line, Message &msg)
{
	msg.prefix.clear();
	msg.command.clear();
	msg.params.clear();

	std::string s = line;
	while (!s.empty() && (s[s.size() - 1] == '\n' || s[s.size() - 1] == '\r'))
		s.erase(s.size() - 1);

	std::istringstream iss(s);
	std::string word;

	if (!(iss >> word))
		return false;
	if (word[0] == ':')
	{
		msg.prefix = word.substr(1);
		if (!(iss >> word))
			return false;
	}
	for (size_t i = 0; i < word.size(); i++)
		word[i] = std::toupper(static_cast<unsigned char>(word[i]));
	msg.command = word;

	while (iss >> word)
	{
		if (word[0] == ':')
		{
			std::string rest;
			std::getline(iss, rest);
			msg.params.push_back(word.substr(1) + rest);
			break;
		}
		msg.params.push_back(word);
	}
	return true;
}

typedef void (*CmdHandler)(Server &, Client &, const Message &);

void cmdQuit(Server &srv, Client &client, const Message &msg)
{
	std::string reason = "Client Quit";

	if (!msg.params.empty())
		reason = msg.params[0];

	std::string quitMsg = ":" + client.getNick() + "!" + client.getUser() + "@host QUIT :" + reason;
	
	std::map<std::string, Channel *> &channels = srv.getChannels();

	for (std::map<std::string, Channel *>::iterator it = channels.begin();
		it != channels.end(); it++)
	{
		if (it->second->isMember(client.getFd()))
		{
			const std::set<int> &members = it->second->getMembers();

			for (std::set<int>::const_iterator mit = members.begin();
				mit != members.end(); ++mit)
			{
				if (*mit == client.getFd())
					continue;

				Client *member = srv.findClient(*mit);
				if (member)
					srv.sendTo(*member, quitMsg);
			}
		}
	}
	srv.sendTo(client, "ERROR :Closing Link: " + reason);
	client.setToDisconnect(true);
}


void cmdPing(Server &srv, Client &client, const Message &msg)
{
	if (msg.params.empty())
	{
		srv.sendTo(client, numeric(client, "409", "", "No origin specified"));
		return;
	}
	srv.sendTo(client, "PONG ircserv :" + msg.params[0]);
}

void cmdPong(Server &srv, Client &client, const Message &msg)
{
    (void)srv;
    (void)client;
    (void)msg;
}

bool parseCommand(Server &server, Client &client, Message &msg)
{
	static std::map<std::string, CmdHandler> cmds;

	if (cmds.empty())
	{
		cmds["PASS"]    = &cmdPass;
		cmds["NICK"]    = &cmdNick;
		cmds["USER"]    = &cmdUser;
		cmds["JOIN"]    = &cmdJoin;
		cmds["PART"]    = &cmdPart;
		cmds["PRIVMSG"] = &cmdPrivmsg;
		cmds["QUIT"]    = &cmdQuit;
		cmds["PING"]    = &cmdPing;
		cmds["KICK"]    = &cmdKick;
		cmds["INVITE"]  = &cmdInvite;
		cmds["TOPIC"]   = &cmdTopic;
		cmds["MODE"]    = &cmdMode;
		cmds["PONG"] = &cmdPong;
	}

	std::map<std::string, CmdHandler>::iterator it = cmds.find(msg.command);

	if (it == cmds.end())
	{
		server.sendTo(client, numeric(client, "421", msg.command));
		return true;
	}
	if (!client.isRegistered() && msg.command != "PASS" && msg.command != "NICK"
		&& msg.command != "USER" && msg.command != "QUIT")
	{
		server.sendTo(client, numeric(client, "451"));
		return true;
	}

	it->second(server, client, msg);
	return true;
}

//int main()
//{
//	std::string tests[8];

//	tests[0] = "JOIN #chan";
//	tests[1] = "PRIVMSG #chan :salut tout le monde";
//	tests[2] = ":nick!user@host PRIVMSG bob :hey";
//	tests[3] = "NICK bob";
//	tests[4] = "PRIVMSG bob :";
//	tests[5] = "          ";
//	tests[6] = "";
//	tests[7] = "NICK    bob";

//	Message tartocitron;
//	for (int i = 0; i < 8 ; i++)
//	{
//		std::cout << "--- [" << tests[i] << "]\n";
//		if (parseMessage(tests[i], tartocitron) == false)
//			std::cerr << "parse error !\n";
//		else
//		{
//			std::cout << "parse nickel !\n";
//			printtarto(tartocitron);
//			parseCommand(tartocitron);
//		}

//	}
//}
