#include "Server.hpp"
#include <sstream>
#include <cctype>
#include <iostream>
#include <vector>
#include <map>

//void	printtarto(Message tartocitron)
//{
//	std::cout << "prefix  : [" << tartocitron.prefix << "]\n";
//	std::cout << "command : [" << tartocitron.command << "]\n";
//	for (size_t i = 0; i < tartocitron.params.size(); i++)
//		std::cout << "param " << i << " : [" << tartocitron.params[i] << "]\n";

//}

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

void cmdNick(Server &srv, Client &client, const Message &msg)
{
	if (msg.params.empty())
		return;

	client.setNick(msg.params[0]);

	std::cout << "dans NICK" << std::endl;
	srv.sendTo(client, "DEBUG DE REPONSE :coucou");
}

void cmdUser(Server &Server, Client &client, const Message &msg)
{
	if (msg.params.size() < 4)
		return;

	client.setUser(msg.params[0]);
	client.setRealname(msg.params[3]);
	(void)Server;
	std::cout << "dans USER" << std::endl;
}
void cmdPass(Server &Server, Client &client, const Message &msg)
{
	if (msg.params.empty())
		return;
	(void)client;
	(void)Server;
	std::cout << "dans PASS" << std::endl;
}

void cmdJoin(Server &Server, Client &client, const Message &msg)
{
	if (msg.params.empty())
		return;
	(void)client;
	(void)Server;
	std::cout << "dans JOIN" << std::endl;
}

void cmdPart(Server &Server, Client &client, const Message &msg)
{
	if (msg.params.empty())
		return;
	(void)client;
	(void)Server;
	std::cout << "dans PART" << std::endl;
}

void cmdPrivmsg(Server &Server, Client &client, const Message &msg)
{
	if (msg.params.size() < 2)
		return;

	(void)client;
	(void)Server;
	std::cout << "dans PRIVMSG" << std::endl;
}

void cmdQuit(Server &Server, Client &client, const Message &msg)
{
	(void)client;
	(void)msg;
	(void)Server;
	std::cout << "dans QUIT" << std::endl;
}

void cmdPing(Server &Server, Client &client, const Message &msg)
{
	if (msg.params.empty())
		return;

	(void)client;
	(void)Server;
	std::cout << "dans PING" << std::endl;
}

void cmdKick(Server &Server, Client &client, const Message &msg)
{
	if (msg.params.size() < 2)
		return;

	(void)client;
	(void)Server;
	std::cout << "dans KICK" << std::endl;
}

void cmdInvite(Server &Server, Client &client, const Message &msg)
{
	if (msg.params.size() < 2)
		return;

	(void)client;
	(void)Server;
	std::cout << "dans INVITE" << std::endl;
}

void cmdTopic(Server &Server, Client &client, const Message &msg)
{
	if (msg.params.empty())
		return;

	(void)client;
	(void)Server;
	std::cout << "dans TOPIC" << std::endl;
}

void cmdMode(Server &Server, Client &client, const Message &msg)
{
	if (msg.params.size() < 2)
		return;

	(void)client;
	(void)Server;
	std::cout << "dans MODE" << std::endl;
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
	}

	std::map<std::string, CmdHandler>::iterator it = cmds.find(msg.command);

	if (it == cmds.end())
	{
		std::cerr << msg.command << " :Unknown command\n";
		return false;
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