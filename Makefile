# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: adores <adores@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/10/19 21:39:38 by Mario             #+#    #+#              #
#    Updated: 2026/12/23 12:43:17 by adores           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME	= ircserv
CXX		= c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98
CPPFLAGS = -Isrc -Isrc/server -Isrc/channel -Isrc/client -Isrc/commands -Isrc/parsing -Isrc/server/commands
OBJS	= obj/main.o obj/Server.o obj/Client.o obj/Parser.o obj/RegistrationCommands.o obj/Channel.o obj/ChannelCommands.o

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

obj/main.o: main.cpp
	mkdir -p obj
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

obj/Server.o: src/server/Server.cpp
	mkdir -p obj
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

obj/Client.o: src/client/Client.cpp
	mkdir -p obj
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

obj/Channel.o: src/channel/Channel.cpp
	mkdir -p obj
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

obj/RegistrationCommands.o: src/server/commands/RegistrationCommands.cpp
	mkdir -p obj
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

obj/ChannelCommands.o: src/server/commands/ChannelCommands.cpp
	mkdir -p obj
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

obj/Parser.o: src/parsing/Parser.cpp
	mkdir -p obj
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@
	
clean:
	rm -f main.o Server.o Client.o
	rm -rf obj

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
