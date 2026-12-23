#include "ChannelCommands.hpp"
#include "Server.hpp"
#include "Channel.hpp"

/*static bool is_channel_command(Command& cmd){
	return (cmd.name == "JOIN" || cmd.name == "PART" || cmd.name == "PRIVMSG" || cmd.name == "QUIT");
}*/

static bool is_val_channel_name(const std::string &name)
{
	if (name.size() < 2)
		return false;
	if(name[0] != '#' && name[0] != '&')
			return false;
	for(size_t i = 0; i < name.size(); i++)
	{
		if(name[i] == ' ' || name[i] == ',' || name[i] == '\a')
			return false;
	}
	return true;
}

static void handle_join(Server *server, Client& client, Command& cmd)
{
	if(cmd.name == "JOIN")
	{
		if(cmd.params.empty())
		{
			server->send_numeric(client, ERR_NEEDMOREPARAMS, "JOIN", "Not enough parameters");
			return;
		
		}
		if (!is_val_channel_name(cmd.params[0]))
		{
			server->send_numeric(client, ERR_NOSUCHCHANNEL, cmd.params[0], "No such channel");
			return;
		}
		Channel *chan = server->find_channel(cmd.params[0]);
		if(!chan)
		{	
			chan = server->add_channel(cmd.params[0]);
			chan->add_member(&client);
			chan->add_admin(&client);
		}
		else
		{
			if (chan->is_member(&client))
				return ;
			if(chan->is_invite_only() && !chan->is_invited(&client))
			{
				server->send_numeric(client, ERR_INVITEONLYCHAN, chan->get_name(), "Cannot join channel (+i)");
				return;
			}
			std::string key;
			if (cmd.params.size() > 1)
				key = cmd.params[1];
			if (!chan->get_pass().empty() && chan->get_pass() != key)
			{
				server->send_numeric(client, ERR_BADCHANNELKEY, chan->get_name(), "Cannot join channel (+k)");
				return ;
			}
			
			if(chan->get_limit() > 0 && chan->member_count() >= chan->get_limit())
			{
				server->send_numeric(client, ERR_CHANNELISFULL, chan->get_name(), "Cannot join channel (+l)");
				return;
			}
			chan->add_member(&client);
		}
		std::string msg = ":" + client.get_nickname() + "!" + client.get_username() + "@localhost JOIN " + chan->get_name();
		chan->broadcast_msg(*server, msg, NULL);
		if(!chan->get_topic().empty())
			server->send_numeric(client, RPL_TOPIC, chan->get_name(), chan->get_topic());
		server->send_numeric(client, RPL_NAMREPLY, "= " + chan->get_name(), chan->names_list());
		server->send_numeric(client, RPL_ENDOFNAMES, chan->get_name(), "End of /NAMES list");
	}
		
}

int Server::handle_channel_commands(Client &client, Command &cmd)
{
	if (cmd.name == "JOIN")
	{
		handle_join(this, client, cmd);
		return (1);
	}
	return (0);
}


