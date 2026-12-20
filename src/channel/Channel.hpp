#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include "Client.hpp"
#include <string>
#include <vector>
class Client;

class Channel
{
	private:
		std::string	_name;
		std::string	_topic;
		size_t		_lim_max;
		std::string	_pass;
	public:
		Channel();
		~Channel();
		std::string get_name();
		std::string get_topic();
		size_t get_limit();
		std::vector<Client*> members;
		std::vector<Client*> admins;
		std::vector<Client*> invited;
};




#endif