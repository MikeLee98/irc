/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adores <adores@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 21:31:35 by Mario             #+#    #+#             */
/*   Updated: 2026/12/24 11:26:25 by adores           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <string>
#include "Channel.hpp"

class Client
{
	private:
		int 					_client_fd;
		std::string 			_ibuffer;
		std::string 			_obuffer;
		std::string 			_nickname;
		std::string 			_username;
		std::string 			_realname;
		bool 					_auth_f;
		bool 					_regist_f;
		bool 					_discon_f;
		std::vector<Channel *>	_channels;

		Client();
		Client(const Client &other);
		Client &operator=(const Client &other);

	public:
		~Client();

		Client(int client_fd);
		int get_client_fd() const;
		void append_data(const std::string &bytes_read);
		bool extract_line(std::string &line);
		void queue_message(const std::string &str);
		bool has_pending_output() const;
		const std::string &get_obuffer() const;
		void remove_bytes_sent(size_t bytes_sent);

		std::vector<Channel *>& get_client_channels();
		const std::string &get_nickname() const;
		const std::string &get_username() const;
		const std::string &get_realname() const;
		bool get_auth_flag() const;
		bool get_regist_flag() const;
		bool get_discon_flag() const;
		void set_nickname(const std::string &nickname);
		void set_username(const std::string &username);
		void set_realname(const std::string &realname);
		void set_auth_flag(bool value);
		void set_discon_flag(bool value);
		void set_regist_flag(bool value);
		std::string get_prefix() const;
	};

#endif
