#include "Command.hpp"

static void tryWelcome(Server &srv, Client &client)
{
	if (client.isRegistered() && !client.getWelcomed())
	{
		std::string welcome = "Welcome to the IRC Network, " + client.getNick() + '!' + client.getUser() + "@host";
		srv.sendTo(client, numeric(client, "001", "", welcome));
		srv.sendTo(client, numeric(client, "002", "", "Your host is ircserv, running version 1.0"));
		srv.sendTo(client, numeric(client, "003", "", "This server was created today"));
		srv.sendTo(client, numeric(client, "004", "ircserv 1.0 o itkol "));
		client.setWelcomed(true);
	}
}

void	cmdPass(Server &srv, Client &client, const Message &msg)
{
	if (msg.params.empty())
	{
		srv.sendTo(client, numeric(client, "461", "PASS"));
		return;
	}
	if (client.isRegistered())
	{
		srv.sendTo(client, numeric(client, "462", "", "You may not reregister"));
		return;
	}
	if (msg.params[0] != srv.getPassword())
	{
		srv.sendTo(client, numeric(client, "464", "", "Password incorrect"));
		client.setToDisconnect(true);
		return;
	}
	client.setPassOk(true);
	tryWelcome(srv, client);
}


static void broadcastNick(Server &srv, Client &client, const std::string &oldNick, const std::string &newNick)
{
	std::string line = ":" + oldNick + "!" + client.getUser() + "@host NICK :" + newNick;

	std::set<int> recipients;

	const std::map<std::string, Channel *> &channels = srv.getChannels();

	for (std::map<std::string, Channel *>::const_iterator it = channels.begin();
		it != channels.end(); ++it)
	{
		if (it->second->isMember(client.getFd()))
		{
			const std::set<int> &members = it->second->getMembers();

			for (std::set<int>::const_iterator mit = members.begin();
				mit != members.end(); ++mit)
				recipients.insert(*mit);
		}
	}

	recipients.insert(client.getFd());
	for (std::set<int>::const_iterator it = recipients.begin();
		it != recipients.end(); ++it)
	{
		Client *target = srv.findClient(*it);
		if (target)
			srv.sendTo(*target, line);
	}
}


void cmdNick(Server &srv, Client &client, const Message &msg)
{
	if (msg.params.empty())
	{
		srv.sendTo(client, numeric(client, "431", "", "No nickname given"));
		return;
	}
	const std::string &nick = msg.params[0];
	if (nick.empty() || nick[0] == '#' || nick[0] == ':')
	{
		srv.sendTo(client, numeric(client, "432", nick, "Erroneous nickname"));
		return;
	}
	Client *other = srv.findClientByNick(nick);
	if (other != NULL && other != &client)
	{
		srv.sendTo(client, numeric(client, "433", nick, "Nickname is already in use"));
		return;
	}
	std::string oldNick = client.getNick();

	if (client.getWelcomed())
	{
		broadcastNick(srv, client, oldNick, nick);
		client.setNick(nick);
	}
	else
	{
		client.setNick(nick);
		tryWelcome(srv, client);
	}
}

void cmdUser(Server &srv, Client &client, const Message &msg)
{
	if (msg.params.size() < 4)
	{
		srv.sendTo(client, numeric(client, "461", "USER"));
		return;
	}
	if (client.isRegistered())
	{
		srv.sendTo(client, numeric(client, "462", "", "You may not reregister"));
		return;
	}
	client.setUser(msg.params[0]);
	client.setRealname(msg.params[3]);
	tryWelcome(srv, client);
}