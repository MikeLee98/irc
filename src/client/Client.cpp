/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Mario <Mario@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 21:31:44 by Mario             #+#    #+#             */
/*   Updated: 2026/12/08 22:12:19 by Mario            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Client.hpp"
#include <unistd.h>

Client::~Client()
{
	close(_client_fd);
}

Client::Client(int client_fd) : _client_fd(client_fd), _auth_f(false), _regist_f(false) {}

int Client::get_client_fd() const
{
	return (_client_fd);
}
