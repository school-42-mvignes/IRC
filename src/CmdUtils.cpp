#include "Command.hpp"

std::vector<std::string> split(const std::string &s, char sep)
{
	std::vector<std::string>	result;
	std::istringstream			iss(s);
	std::string					item;
	
	while(std::getline(iss, item, sep))
		result.push_back(item);
	return (result);
}
