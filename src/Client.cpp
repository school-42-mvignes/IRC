#include "Client.hpp"

Client::Client (int fd) : _fd(fd), _authstate(0) {
	std::cout << "Client connected, fd: " << fd << std::endl;
}

Client::~Client() {
	std::cout << "Client disconnected\n";
	close(_fd);
}

void	Client::addBuf(const char *str, size_t n)
{
	_bufferin.append(str, n);
}

void Client::setNick(const std::string &nick)
{
	this->_nick = nick;
}

void Client::setUser(const std::string &user)
{
	this->_user = user;
}

void Client::setRealname(const std::string &realname)
{
	this->_realname = realname;
}

std::string Client::getNick() const
{
	return this->_nick;
}

std::string Client::getUser() const
{
	return this->_user;
}

int	Client::getFd() const
{
	return (_fd);
}

std::string &Client::getBuf()
{
	return (_bufferin);
}

const std::string& Client::getBufferOut() const
{
	return _bufferout;
}

void Client::appendOut(const std::string &line)
{
	_bufferout += line + "\r\n";
}

bool Client::isBufferOutEmpty() const
{
	if (_bufferout.empty())
		return true;
	return false;
}

void Client::cutBufferOut(size_t bytes)
{
	_bufferout.erase(0, bytes);
}

bool Client::isRegistered() const 
{
	if (_authstate == 2)
		return (true);
	return (false);
}
