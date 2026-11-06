#include "../includes/Channel.hpp"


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

Channel::Channel(const std::string & name) : _name(name), _modei(false), _modet(false), _modek(false), _passwordk(""), _model(0) {}
Channel::~Channel() {}

void	Channel::addMember(int fd) {
	if (isMember(fd))
	{
		std::cout << "Already a member\n";
		return ;
	}
	if (_model > 0 && getNumberMember >= model)
	{
		std::cout << "Limit number or member already reached\n";
		return ;
	}
	_members.include(fd);
	if (isInvited(fd))
		_operators.erase(fd);
}


void	Channel::removeMember(int fd) {
	if (!isMember(fd))
	{
		std::cout << "Not a member\n";
		return ;
	}
	_members.erase(fd);
	if (isOperator(fd))
		_operators.erase(fd);
	if (isInvited(fd))
		_operators.erase(fd);
}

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


bool	Channel::isMember(int fd) const {
	return (_members.count(fd));
}

bool	Channel::isOperator(int fd) const {
	return (_operators.count(fd));
}

bool	Channel::isInvited(int fd) const {
	return (_invited.count(fd));
}

int		Channel::getNumberMember() const {
	return (_members.size());
}