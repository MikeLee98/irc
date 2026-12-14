/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Mario <Mario@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 21:31:35 by Mario             #+#    #+#             */
/*   Updated: 2026/12/14 18:26:09 by Mario            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <string>

class Client
{
	private:
		int 		_client_fd;
		std::string _ibuffer;
		std::string _obuffer;
		std::string _nickname;
		std::string _username;
		bool 		_auth_f;
		bool 		_regist_f;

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
		std::string get_obuffer() const;
		void remove_bytes_sent(size_t bytes_sent);
	};

#endif
