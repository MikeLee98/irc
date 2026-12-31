/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adores <adores@student.42lisboa.com>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 20:03:59 by Mario             #+#    #+#             */
/*   Updated: 2026/12/29 11:23:30 by adores           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP
#define SERVER_HPP

#include "Client.hpp"
#include "Parser.hpp"
#include <string>
#include <vector>
#include <poll.h>
#include <map>
#include <sstream>
#include <set>
#include "ChannelCommands.hpp"
#include <algorithm>

class Channel;

class Server
{
	private:
		int 				_port;
		std::string 		_password;
		int 				_listen_skt;
		std::vector<pollfd> _pollfds;
		std::map<int, Client *> _client_lst;
		std::vector<Channel *> _channels;

		Server();
		Server(const Server &other);
		Server &operator=(const Server &other);

		void process_line(Client &client, const std::string &line);
		int	handle_client_registration(Client& client, Command& cmd);
		int handle_channel_commands(Client &client, Command &cmd);
		template<typename IteratorType>
		void	disconnect_client(IteratorType it, size_t pfidx);
	public:
		~Server();

		Server(int port, const std::string &password);
		void	run();
		void	send_to_client(Client &client, const std::string &msg);
		void	send_numeric(Client &client, const char *numval, const std::string& nickname, const std::string& msg);
		void	broadcast_message(Client& client, const std::string& command, const std::string& params);
		bool	client_nick_taken(const std::string& name) const;
		Channel *find_channel(const std::string &name);
		Channel* add_channel(std::string &name);
		Client *find_nick(const std::string &nick);
		void	remove_channel(Channel *channel);
		void	remove_client_from_channels(Client &client);
		void	notify_channel_peers(Client &client, const std::string &msg);

		//replies
		void	show_topic_whotime(Client& client, Channel& channel);
		void	reply_topic(Client& client, Channel& channel);
		void	reply_notopic(Client& client, Channel& channel);
		void	reply_client_registration(Client& client);

};

#endif
