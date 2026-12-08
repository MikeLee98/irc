/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Mario <Mario@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 20:03:59 by Mario             #+#    #+#             */
/*   Updated: 2026/12/06 18:33:35 by Mario            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP
#define SERVER_HPP

#include <string>
#include <vector>
#include <poll.h>

class Server
{
	private:
		int _port;
		std::string _password;
		int _listen_skt;
		std::vector<pollfd> _pollfds;

		Server(const Server &other);
		Server &operator=(const Server &other);

	public:
		~Server();
		Server(int port, const std::string &password);
		void run();
};

#endif
