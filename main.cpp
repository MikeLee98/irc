/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Mario <Mario@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/19 20:49:45 by Mario             #+#    #+#             */
/*   Updated: 2026/12/07 01:37:37 by Mario            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include <iostream>
#include <cstdlib>

bool portvalid(char *str, int &port)
{
	port = std::atoi(str);
	if (port)
		return (true);
	return (false);
}

int main(int argc, char **argv)
{
	if (argc != 3)
		return (1);
	int port;
	if (!portvalid(argv[1], port))
		return (1);
	try
	{
		Server server(port, argv[2]);
		server.run();
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
		return (1);
	}
}
