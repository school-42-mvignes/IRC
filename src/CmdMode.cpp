#include "Command.hpp"

void	sendMessToMembers(Server &srv, Client &client, Channel *chan, std::string c, bool sign, const std::string &arg)
{
	std::string line = ":" + client.getNick() + "!" + client.getUser() + "@host MODE " + chan->getName();
	if (sign)
		line += " +" + c;
	else
		line += " -" + c;
	if (!arg.empty())
		line += " " + arg;
	line += "\r\n";
	const std::set<int>	&members = chan->getMembers();
	for (std::set<int>::const_iterator cit = members.begin(); cit != members.end(); ++cit) 
	{
		Client	*m = srv.findClient(*cit);
		if (!m)
			continue;
		srv.sendTo(*m, line);
	}
}

void	manage_modek(Server &srv, Client &client, Channel *chan, std::string &arg, bool sign)
{
	std::string channel = chan->getName();
	if (sign == true && chan->getModek() == true)
	{
		srv.sendTo(client, numeric(client, "467", channel));
		return ;
	}
	else if (sign == true)
		chan->setModek(sign, arg);
	else if (sign == false)
	{
		if (arg != chan->getPassw()) 
		{
			srv.sendTo(client, numeric(client, "475", channel));
			return ;
		}
		else
			chan->setModek(sign, arg);
	}
	sendMessToMembers(srv, client, chan, "k", sign, arg);
}

void	manage_modeo(Server &srv, Client &client, Channel *chan, std::string &arg, bool sign)
{
	Client *target = srv.findClientByNick(arg);
	if (target == NULL)
	{
		srv.sendTo(client, numeric(client, "401", arg));
		return ;
	}
	int	fdtarget = target->getFd();
	if (!chan->isMember(fdtarget))
	{
		srv.sendTo(client, numeric(client, "441", arg + " " + chan->getName()));
		return ;
	}
	chan->addOperator(fdtarget);
	sendMessToMembers(srv, client, chan, "o", sign, arg);
}

void	manage_model(Server &srv, Client &client, Channel *chan, const std::string &arg)
{
	int count = 0;
	if (!arg.empty() && arg[0] == '0')
		chan->setModel(0);
	else
	{
		for (int i = 0; arg[i]; i++)
		{
			if (!isdigit(arg[i]) || i > 5 || count > 65535)
			{
				srv.sendTo(client, numeric(client, "461", "MODE"));
				return ;
			}
			count = count * 10 + (arg[i] - 0);
		}
	}
	chan->setModel(count);
	bool sign = true;
	if (count == 0)
		sign = false;
	sendMessToMembers(srv, client, chan, "l", sign, arg);
}

void	execMode(Server &srv, Client &client, Channel *chan, std::vector<std::string> &arg)
{
	std::string params = arg[1];
	bool	sign = true;
	size_t j = 2;
	for (size_t i = 0; params[i] != 0; i++)
	{
		switch (params[i])
		{
			case '+':
				sign = true;
				break;
			
			case '-':
				sign = false;
				break;

			case 'i':
				chan->setModei(sign);
				sendMessToMembers(srv, client, chan, "i", sign);
				break;

			case 't':
				chan->setModet(sign);
				sendMessToMembers(srv, client, chan, "t", sign);
				break;

			case 'k':
				if (j >= arg.size())
					srv.sendTo(client, numeric(client, "472", "k"));
				else
					manage_modek(srv, client, chan, arg[j++], sign);
				break;

			case 'o':
				if (j >= arg.size())
					srv.sendTo(client, numeric(client, "472", "o"));
				else
					manage_modeo(srv, client, chan, arg[j++], sign);
				break;

			case 'l':
				if (sign == false)
					manage_model(srv, client, chan, "0");
				else if (j >= arg.size())
					srv.sendTo(client, numeric(client, "461", "MODE"));
				else
					manage_model(srv, client, chan, arg[j++]);
				break;

			default:
				srv.sendTo(client, numeric(client, "472", std::string(1, params[i])));
				break;
		}
	}
}

void	displayMode(Server &srv, Client &client, Channel *chan)
{
	std::string line = ":server 324 " + client.getNick() + " " + chan->getName() + " ";
	std::string param;
	if (chan->getModei())
		param += "i";
	if (chan->getModet())
		param += "t";
	if (chan->getModek())
		param += "k";
	if (chan->getModel() > 0)
		param += "l";
	if (chan->getModek())
		param += " " + chan->getPassw();
	if (chan->getModel())
		param += " " + chan->getModel();
	if (!param.empty())
		line += "+" + param;
	line += "\r\n";
	srv.sendTo(client, line);
}

void	cmdMode(Server &srv, Client &client, const Message &msg)
{
	if (!client.isRegistered())
	{
		srv.sendTo(client, numeric(client, "451"));
		return;
	}
	if (msg.params.size() == 0 || msg.params[1][0] == '\0')
	{
		srv.sendTo(client, numeric(client, "461", "MODE"));
		return;
	}
	const std::string	&channel = msg.params[0];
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
	if (msg.params.size() == 1)
		displayMode(srv, client, chan);
	std::vector<std::string> params = msg.params;
	execMode(srv, client, chan, params);
}
