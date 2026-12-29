/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adores <adores@student.42lisboa.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 20:12:26 by Mario             #+#    #+#             */
/*   Updated: 2026/12/29 11:44:24 by adores           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include <sys/socket.h>
#include <stdexcept>
#include <unistd.h>
#include <fcntl.h>
#include <cstring>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <iostream>

Server::~Server()
{
	// delete open clients
	for (std::map<int, Client *>::iterator it = _client_lst.begin(); it !=_client_lst.end(); ++it)
		delete it->second;
	// close listening socket
	if (_listen_skt != -1)
		close(_listen_skt);
	for(size_t i = 0; i < _channels.size(); i++)
	 	delete _channels[i];
}

Server::Server(int port, const std::string &password) : _port(port), _password(password), _listen_skt(-1)
{
	// creates a socket
	_listen_skt = socket(AF_INET, SOCK_STREAM, 0);
	if (_listen_skt == -1)
		throw std::runtime_error("socket() failed");
	// set socket options to reuse address
	int reuseaddr = 1;
	if (setsockopt(_listen_skt, SOL_SOCKET, SO_REUSEADDR, &reuseaddr, sizeof(int)) == -1)	
	{
		close(_listen_skt);
		throw std::runtime_error("socket config failed (reuse address)");
	}
	// set socket to non-blocking
	if (fcntl(_listen_skt, F_SETFL, O_NONBLOCK) == -1)
	{
		close(_listen_skt);
		throw std::runtime_error("socket config failed (non-blocking)");
	}
	// bind the socket to an address/port
	sockaddr_in addr;
	memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_port = htons(_port);
	addr.sin_addr.s_addr = htonl(INADDR_ANY);
	if (bind(_listen_skt, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) == -1)
	{
		close(_listen_skt);
		throw std::runtime_error("bind() failed (port in use or unauthorized)");
	}
	// set to listen
	if (listen(_listen_skt, SOMAXCONN) == -1)
	{
		close(_listen_skt);
		throw std::runtime_error("listen() failed");
	}
	pollfd listen_pfd;
	listen_pfd.fd = _listen_skt;
	listen_pfd.events = POLLIN;
	listen_pfd.revents = 0;
	_pollfds.push_back(listen_pfd);
}

template<typename IteratorType>
void	Server::disconnect_client(IteratorType it, size_t pfidx){
	std::cout << _pollfds[pfidx].fd << " client disconnected" << std::endl;
	remove_client_from_channels(*it->second);
	delete it->second;
	_client_lst.erase(it);
	_pollfds.erase(_pollfds.begin() + pfidx);
}

void Server::run()
{
    // main loop
    while (true)
    {
        // wait for events
        if (poll(&_pollfds[0], _pollfds.size(), -1) == -1)
            throw (std::runtime_error("poll() failed"));
        // check each fd
        for (size_t i = 0; i < _pollfds.size(); i++)
        {
            // skip fds with no events
            if (_pollfds[i].revents == 0)
                continue ;
            // new connection
            if (_pollfds[i].fd == _listen_skt && _pollfds[i].revents & POLLIN)
            {
                // accept client
                int client_fd = accept(_listen_skt, NULL, NULL);
                if (client_fd == -1)
                {
					std::cerr << "failed connection" << std::endl;
					continue ;
				}
				// set non-blocking
				if (fcntl(client_fd, F_SETFL, O_NONBLOCK) == -1)
				{
					close(client_fd);
					std::cerr << "socket config failed (non-blocking)" << std::endl;
					continue ;
				}
				Client *client = NULL;
				try
				{
					// create client
					client = new Client(client_fd);
					_client_lst[client_fd] = client;
					// create poll entry
					pollfd client_pollfd;
					client_pollfd.fd = client_fd;
					client_pollfd.events = POLLIN;
					client_pollfd.revents = 0;
					// add entry to poll list
					_pollfds.push_back(client_pollfd);
					std::cout << client_fd << " client connected" << std::endl;
				}
				catch(const std::exception& e)
				{
					if (client == NULL)
						close(client_fd);
					else
					{
						_client_lst.erase(client_fd);
						delete client;		
					}
					std::cerr << e.what() << '\n';
				}
			}
			// read from client
			else if (_pollfds[i].revents & POLLIN)
			{
				char buffer[4096];
				ssize_t bytes_read = recv(_pollfds[i].fd, buffer, sizeof(buffer), 0);
				// if the client sends data
				if (bytes_read > 0)
				{
					std::string str(buffer, bytes_read);
					std::map<int, Client *>::iterator it = _client_lst.find(_pollfds[i].fd);
					if (it != _client_lst.end())
					{
						it->second->append_data(str);
						std::string line;
						while (it->second->extract_line(line))
							process_line(*it->second, line);
					}
				}
				// if the client disconnects
				else if (bytes_read <= 0)
				{
					std::cout << _pollfds[i].fd << " client disconnected" << std::endl;
					std::map<int, Client *>::iterator it = _client_lst.find(_pollfds[i].fd);
					if (it != _client_lst.end())
					{
						delete it->second;
						_client_lst.erase(it);
					}
					_pollfds.erase(_pollfds.begin() + i);
					i--;
					continue ;
				}
			}
			if (_pollfds[i].revents & POLLOUT)
			{
				std::map<int, Client *>::iterator it = _client_lst.find(_pollfds[i].fd);
				if (it != _client_lst.end())
				{
					ssize_t bytes_sent = send(it->first, it->second->get_obuffer().c_str(), it->second->get_obuffer().size(), 0);
					if (bytes_sent == -1)
					{
						/*
						std::cout << _pollfds[i].fd << " client disconnected" << std::endl;
						delete it->second;
						_client_lst.erase(it);
						_pollfds.erase(_pollfds.begin() + i);
						*/
						this->disconnect_client(it, i--);
						continue ;
					}
					it->second->remove_bytes_sent(static_cast<size_t>(bytes_sent));
					if (!it->second->has_pending_output())
					{
						if (it->second->get_discon_flag()){
							this->disconnect_client(it, i--);
							continue;
						}
						_pollfds[i].events &= ~POLLOUT;
					}
				}
			}
		}
	}
}

void Server::process_line(Client &client, const std::string &line)
{
	std::cout << client.get_client_fd() << ": " << line << std::endl;
	Command cmd = parse_line(line);
	if (handle_client_registration(client, cmd)) return ;
	if (handle_channel_commands(client, cmd)) return ;
	if (!client.get_regist_flag()) {
		
		return ;
	};
}

void Server::send_to_client(Client &client, const std::string &msg)
{
	client.queue_message(msg);
	for (size_t i = 1; i < _pollfds.size(); i++)
	{
		if (_pollfds[i].fd == client.get_client_fd())
		{
			_pollfds[i].events |= POLLOUT;
			break ;
		}
	}
}

void Server::send_numeric(Client &client, int numval, const std::string& params, const std::string &msg){
	std::string nickname = client.get_nickname();
	if (!nickname.size()) nickname = "*";
	std::ostringstream numeric_msg;
	numeric_msg << ":localhost " << numval << " " << nickname << " " << params << " :" << msg;
	this->send_to_client(client, numeric_msg.str());
	return ;
}

bool Server::client_nick_taken(const std::string& name) const{
	std::map<int, Client *>::const_iterator it;
	for (it = _client_lst.begin(); it != _client_lst.end(); it++){
		if (it->second->get_nickname() == name) return true;
	}
	return false;
}

void    Server::broadcast_message(Client& client, const std::string& command, const std::string& params){
    std::string msg = client.get_prefix()+ " " + command + " " + params;
    std::set<Client*> recips;
	std::vector<Channel *> channels;
	if (channels.size()){
	
		for (size_t i = 0; i < channels[i]->get_members().size();i++){
			for (size_t j = 0 ; j < channels[i]->get_members().size(); j++){
				recips.insert(channels[i]->get_members()[j]);
			}
		}
	}
	recips.insert(&client);
	for (std::set<Client *>::iterator it = recips.begin(); it != recips.end(); it++)
	{
		send_to_client(**it, msg);
	}
    return ;
}

Channel* Server::find_channel(const std::string &name)
{
	for(size_t i = 0; i < _channels.size(); i++)
	{
		if(_channels[i]->get_name() == name)
			return (_channels[i]);
	}
	return NULL;
}

Channel* Server::add_channel(std::string &name)
{
	Channel *chan = new Channel(name);
	try
	{
		_channels.push_back(chan);
	}
	catch (...)
	{
		delete chan;
		throw;
	}
	return (chan);
}

Client * Server::find_nick(const std::string &nick)
{
	for(std::map<int, Client *>::iterator it = _client_lst.begin(); it != _client_lst.end(); ++it)
	{
		if(it->second->get_nickname() == nick)
			return(it->second);
	}
	return NULL;
}

void	Server::remove_channel(Channel *channel)
{
	std::vector<Channel*>::iterator it = std::find(_channels.begin(), _channels.end(), channel);
	if (it == _channels.end())
		return ;
	_channels.erase(it);
	delete channel;
}
// server replies

void	Server::show_topic_whotime(Client& client, Channel& channel){
	if (channel.get_topic_setat()) {
		std::ostringstream param;
		param << channel.get_topic_setter() << " " << channel.get_topic_setat();
		this->send_numeric(client, RPL_TOPICWHOTIME, channel.get_name(), param.str());
	}
	return ;
}

void	Server::reply_topic(Client& client, Channel& channel){
	//std::string topicstr = channel.get_topic();
//	if (topicstr.empty()) topicstr = "No topic is set";
	this->send_numeric(client, RPL_TOPIC, channel.get_name(), channel.get_topic());
	this->show_topic_whotime(client, channel);
}


void	Server::reply_notopic(Client& client, Channel& channel){
	this->send_numeric(client, RPL_NOTOPIC, channel.get_name(), "No topic is set");
	this->show_topic_whotime(client, channel);
}

void Server::remove_client_from_channels(Client &client)
{
	for(size_t i = _channels.size(); i > 0; i--)
	{
		Channel *chan = _channels[i - 1];
		if(chan->is_member(&client))
		{
			chan->remove_member(&client);
			if(chan->is_empty())
				remove_channel(chan);
		}
	}
}

void	Server::notify_channel_peers(Client &client, const std::string &msg)
{
	std::set<Client *> neighbours;
	for(size_t i = 0; i < _channels.size(); i++)
	{
		if(_channels[i]->is_member(&client))
		{
			const std::vector<Client*> &members = _channels[i]->get_members();
			for(size_t j = 0; j < members.size(); j++)
				neighbours.insert(members[j]);
		}
	}
	neighbours.erase(&client);
	std::set<Client *>::iterator it;
	for (it = neighbours.begin(); it != neighbours.end(); ++it)
		send_to_client(**it, msg);
}