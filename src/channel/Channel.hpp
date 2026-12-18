#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include <string>
#include "Client.hpp"
#include <vector>

class Channel
{
	private:
		std::string	_name;
		std::string	_topic;
		size_t		_lim_max;
		std::string	_pass;
		std::vector<Client*> _members;
		std::vector<Client*> _admins;
		std::vector<Client*> _invited;
	public:
		Channel();
		~Channel();
		std::string get_name();
		std::string get_topic();
		size_t get_limit();
};




#endif