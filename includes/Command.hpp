#ifndef COMMAND_HPP
# define COMMAND_HPP

#include "Server.hpp"

bool parseMessage(const std::string &line, Message &msg);
bool parseCommand(Server &server, Client &client, Message &msg);
void cmdJoin(Server &srv, Client &client, const Message &msg);

# endif