#ifndef CHANNEL_HPP
# define CHANNEL_HPP

#include <string>
#include <set>

class Channel
{
private:
	const std::string	_name;
	std::string			_topic;

	std::set<int>		_operators;
	std::set<int>		_members;
	std::set<int>		_invited;
	bool				_modei;
	bool				_modet;
	bool				_modek;
	std::string			_passwordk;
	int					_model;

	Channel(const Channel &src);
	Channel	&operator=(const Channel &src);

public:
	Channel(const std::string & name);
	~Channel();
	void				addMember(int fd);
	void				removeMember(int fd);
	bool				isEmpty() const;
	void				addOperator(int fd);
	void				removeOperator(int fd);
	void				addInvited(int fd);
	void				removeInvited(int fd);
	std::string			getName() const;
	void				setTopic(const std::string & name);
	std::string			getTopic() const;
	void				setModei(bool what);
	void				setModet(bool what);
	void				setModek(bool what, const std::string & password);
	void				setModel(int max);
	std::string			getAllMode() const ;
	bool				getModei() const;
	bool				getModet() const ;
	bool				getModek() const;
	int					getModel() const;
	const std::set<int>	&getMembers() const;
	bool				isMember(int fd) const;
	bool				isOperator(int fd) const;
	bool				isInvited(int fd) const;
	int					getNumberMember() const;
};


# endif