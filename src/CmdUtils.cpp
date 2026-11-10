/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CmdUtils.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maxcote <maxcote@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 16:48:51 by maxcote           #+#    #+#             */
/*   Updated: 2026/11/10 16:48:52 by maxcote          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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
