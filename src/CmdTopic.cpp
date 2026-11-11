#include "Command.hpp"

static void	changetopic(Server &srv, Client &client, Channel *chan, const std::string &topic)
{
	if (chan->getModet() && !chan->isOperator(client.getFd()))
	{
		srv.sendTo(client, numeric(client, "482"));
		return;
	}
	chan->setTopic(topic);
	std::string line = clientPrefix(client) + "TOPIC " + chan->getName() + " :" + topic;
	sendToMembers(srv, chan, line);
}

void	cmdTopic(Server &srv, Client &client, const Message &msg)
{
	if (!requireRegistered(srv, client))
		return;
	if (msg.params.empty())
	{
		srv.sendTo(client, numeric(client, "461", "TOPIC"));
		return;
	}
	std::string channel = msg.params[0];
	Channel	*chan = findMemberChannel(srv, client, channel);
	if (chan == NULL)
		return;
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
