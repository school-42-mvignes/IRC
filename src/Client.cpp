/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maxcote <maxcote@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 16:46:54 by maxcote           #+#    #+#             */
/*   Updated: 2026/11/10 16:46:55 by maxcote          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Client.hpp"

Client::Client (int fd) : _fd(fd), _passOk(false), _welcomed(false), _toDisconnect(false)
{
	std::cout << "Client connected, fd: " << fd << std::endl;
}

Client::~Client()
{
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
	if (_passOk == true && !_nick.empty() && !_user.empty())
		return (true);
	return (false);
}

bool Client::getPassOk() const
{
	return _passOk;
}

void Client::setPassOk(bool state)
{
	this->_passOk = state;
}

bool Client::getWelcomed() const
{
	return _welcomed;
}

void Client::setWelcomed(bool state)
{
	this->_welcomed = state;
}

bool Client::getToDisconnect() const
{
	return _toDisconnect;
}

void Client::setToDisconnect(bool state)
{
	this->_toDisconnect = state;
}
