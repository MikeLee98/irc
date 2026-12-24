/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adores <adores@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 21:31:44 by Mario             #+#    #+#             */
/*   Updated: 2026/12/24 11:26:33 by adores           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Client.hpp"
#include <unistd.h>

Client::~Client()
{
	close(_client_fd);
}

Client::Client(int client_fd) : _client_fd(client_fd),  _auth_f(false), _regist_f(false),_discon_f(false) {}

int Client::get_client_fd() const
{
	return (_client_fd);
}

void Client::append_data(const std::string &bytes_read)
{
	_ibuffer += bytes_read;
}

bool Client::extract_line(std::string &line)
{
	size_t line_end = _ibuffer.find('\n');
	if (line_end == std::string::npos)
		return (false);
	else
	{
		line = _ibuffer.substr(0, line_end);
		_ibuffer.erase(0, line_end + 1);
		size_t last_pos = line.size() - 1;
		if (!line.empty() && line[last_pos] == '\r')
			line.erase(last_pos);
		return (true);
	}
}

void Client::queue_message(const std::string &str)
{
	_obuffer += str + "\r\n";
}

bool Client::has_pending_output() const
{
	return (!_obuffer.empty());
}

const std::string &Client::get_obuffer() const
{
	return (_obuffer);
}

void Client::remove_bytes_sent(size_t bytes_sent)
{
	_obuffer.erase(0, bytes_sent);
}

const std::string &Client::get_nickname() const
{
	return (_nickname);
}

const std::string &Client::get_realname() const
{
	return (_realname);
}

const std::string &Client::get_username() const
{
	return (_username);
}
bool Client::get_auth_flag() const
{
	return (_auth_f);
}

bool Client::get_discon_flag() const
{
	return (_discon_f);
}

bool Client::get_regist_flag() const
{
	return (_regist_f);
}

void Client::set_nickname(const std::string &nickname)
{
	_nickname = nickname;
}

void Client::set_realname(const std::string &realname)
{
	_realname = realname;
}

void Client::set_username(const std::string &username)
{
	_username = username;
}

void Client::set_auth_flag(bool value)
{
	_auth_f = value;
}

void Client::set_regist_flag(bool value)
{
	_regist_f = value;
}


void Client::set_discon_flag(bool value)
{
	_discon_f = value;
}

std::vector<Channel *>&  Client::get_client_channels(){
	return _channels;
}

std::string Client::get_prefix() const
{
	return (":" + _nickname + "!" + _username + "@localhost");
}