#include "Channel.hpp"
#include "client/Client.hpp"
#include "server/Server.hpp"

Channel::Channel(const std::string &name) :_name(name), _lim_max(0), _created_at(std::time(NULL))
{
	_mode.invite_only = false;
	_mode.topic_rest = false;
	_mode.pass_protected = false;
	_mode.user_limit = false;

	_topic.locked = false;
	_topic.setAt = 0;
}

Channel::~Channel(){}

const std::vector<Client*> &Channel::get_members() const
{
	return(this->_members);
}

const std::string &Channel::get_name() const
{
	return(this->_name);
}

const std::string &Channel::get_topic() const
{
	return(this->_topic.topic);
}

size_t Channel::get_limit() const
{
	return(this->_lim_max);
}

std::string Channel::get_pass() const
{
	return(this->_pass);
}


// bool Channel::is_topic_locked() const
// {
// 	return(this->_topic.locked);
// }

void Channel::set_pass(const std::string &pass, bool state)
{
	this->_mode.pass_protected = state;
	this->_pass = pass;
}

bool Channel::is_pass_protected() const
{
	return this->_mode.pass_protected;
}

void Channel::set_topic(const std::string &topic)
{
	this->_topic.topic = topic;
}

bool Channel::is_member(Client *client) const
{
	if (std::find(_members.begin(), _members.end(), client) != _members.end())
		return true;
	else
		return false;
}

bool Channel::is_admin(Client *client) const
{
	if (std::find(_admins.begin(), _admins.end(), client) != _admins.end())
		return true;
	else
		return false;
}

bool Channel::is_invited(Client *client) const
{
	if (std::find(_invited.begin(), _invited.end(), client) != _invited.end())
		return true;
	else
		return false;
}

void Channel::add_member(Client *client)
{
	if (!is_member(client))
		_members.push_back(client);
}

void Channel::add_admin(Client *client)
{
	if (!is_admin(client))
		_admins.push_back(client);
}

void Channel::remove_admin(Client *client)
{
	if (is_admin(client))
		_admins.erase(std::find(_admins.begin(), _admins.end(), client));
}

void Channel::remove_member(Client *client)
{
	if (is_member(client))
		_members.erase(std::find(_members.begin(), _members.end(), client));
	if (is_admin(client))
		_admins.erase(std::find(_admins.begin(), _admins.end(), client));
	if(is_invited(client))
		_invited.erase(std::find(_invited.begin(), _invited.end(), client));
}

size_t Channel::member_count() const
{
	return(_members.size());
}

bool Channel::is_empty() const
{
	return(_members.empty());
}

void Channel::broadcast_msg(Server &server, const std::string &msg, Client *except)
{
	for (size_t i = 0; i < _members.size(); i++)
	{
		if(_members[i] != except)
			server.send_to_client(*_members[i], msg);
	}
}

std::string Channel::names_list() const
{
	std::string result;
	for(size_t i = 0; i < _members.size(); i++)
	{
		if (i > 0)
			result += " ";
		if (is_admin(_members[i]))
			result += "@";
		result += _members[i]->get_nickname();
	}
	return result;
}

void	Channel::set_topic_setter(const std::string& name, time_t time){
	this->_topic.setter = name;
	this->_topic.setAt = time;
	return ;
}
const std::string& Channel::get_topic_setter() const {
	return this->_topic.setter;
}


const time_t& Channel::get_topic_setat() const {
	return this->_topic.setAt;
}

const time_t& Channel::get_created_at() const{
	return this->_created_at;
}

void Channel::set_invite_only(bool state){
	this->_mode.invite_only = state;
}
bool Channel::is_invite_only() const
{
	return(this->_mode.invite_only);
}

bool Channel::is_topic_restricted() const	{
	return this->_mode.topic_rest;
}
void Channel::set_topic_restricted(bool state){
	this->_mode.topic_rest = state;
}

Client *Channel::find_client_by_nick(const std::string nick) {
	std::vector<Client *>::iterator it;
	for (it = this->_members.begin(); it != this->_members.end(); it++)
	{
		if ((*it)->get_nickname() == nick) break ;
	}
	if (it == this->_members.end()) return NULL;
	return (*it);
}
