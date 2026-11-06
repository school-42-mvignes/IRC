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

typedef void (*CmdHandler)(const Message &);

void cmdPass(const Message &msg)    { std::cout << "PASS reçue ("    << msg.params.size() << " params)\n"; }
void cmdNick(const Message &msg)    { std::cout << "NICK reçue ("    << msg.params.size() << " params)\n"; }
void cmdUser(const Message &msg)    { std::cout << "USER reçue ("    << msg.params.size() << " params)\n"; }
void cmdJoin(const Message &msg)    { std::cout << "JOIN reçue ("    << msg.params.size() << " params)\n"; }
void cmdPart(const Message &msg)    { std::cout << "PART reçue ("    << msg.params.size() << " params)\n"; }
void cmdPrivmsg(const Message &msg) { std::cout << "PRIVMSG reçue (" << msg.params.size() << " params)\n"; }
void cmdQuit(const Message &msg)    { std::cout << "QUIT reçue ("    << msg.params.size() << " params)\n"; }
void cmdPing(const Message &msg)    { std::cout << "PING reçue ("    << msg.params.size() << " params)\n"; }
void cmdKick(const Message &msg)    { std::cout << "KICK reçue ("    << msg.params.size() << " params)\n"; }
void cmdInvite(const Message &msg)  { std::cout << "INVITE reçue ("  << msg.params.size() << " params)\n"; }
void cmdTopic(const Message &msg)   { std::cout << "TOPIC reçue ("   << msg.params.size() << " params)\n"; }
void cmdMode(const Message &msg)    { std::cout << "MODE reçue ("    << msg.params.size() << " params)\n"; }

bool parseCommand(Message &msg)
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
	it->second(msg);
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