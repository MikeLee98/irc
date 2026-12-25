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
	std::string msg = client.get_prefix() + " JOIN " + chan->get_name();
	chan->broadcast_msg(*server, msg, NULL);
	if(chan->get_topic().empty())
		server->reply_notopic(client, *chan);
	else
		server->reply_topic(client, *chan);
	server->send_numeric(client, RPL_NAMREPLY, "= " + chan->get_name(), chan->names_list());
	server->send_numeric(client, RPL_ENDOFNAMES, chan->get_name(), "End of /NAMES list");
}

//PRIVMSG <destino> :<texto>
static void handle_privmsg(Server *server, Client& client, Command& cmd)
{
	if(cmd.params.empty())
	{
		server->send_numeric(client, ERR_NORECIPIENT, "", "No recipient given (PRIVMSG)");
		return;
	}
	if(cmd.params.size() < 2 || cmd.params[1].empty())
	{
		server->send_numeric(client, ERR_NOTEXTTOSEND, "", "No text to send");
		return;
	}
	const std::string &target = cmd.params[0];
	std::string msg = client.get_prefix() + " PRIVMSG " + target + " :" + cmd.params[1];
	if (!target.empty() && (target[0] == '#' || target[0] == '&'))
	{
		Channel *chan = server->find_channel(cmd.params[0]);
		if(!chan)
		{
			server->send_numeric(client, ERR_NOSUCHCHANNEL, cmd.params[0], "No such channel");
			return;
		}
		if(!chan->is_member(&client))
		{
			server->send_numeric(client, ERR_CANNOTSENDTOCHAN, cmd.params[0], "Cannot send to channel");
			return;
		}
		chan->broadcast_msg(*server, msg, &client);
	}
	else
	{
		Client *dest = server->find_nick(target);
		if(!dest)
		{
			server->send_numeric(client, ERR_NOSUCHNICK, cmd.params[0], "No such nick/channel");
			return;
		}
		server->send_to_client(*dest, msg);
	}	
}

// TOPIC #channame topic
static void	handle_set_topic(Server *server, Client& client, Command& cmd, Channel *chan){
	/*
	if topic mode is +t and client != operator{
		send_numeric(client, ERR_CHANOPRIVSNEEDED, cmd.params[0], "You're not channel operator");
		return ;
	}
	*/ 
	if (cmd.params[1] == ":")
		chan->set_topic("");
	else
		chan->set_topic(cmd.params[1]);
	chan->set_topic_setter(client.get_nickname(), std::time(NULL));

	std::string bmsg = client.get_prefix() + " TOPIC " + chan->get_name() + " :" + chan->get_topic();
	chan->broadcast_msg(*server, bmsg, NULL);
	return ;
}

static void	handle_show_topic(Server *server, Client& client, Channel *chan){
	if (chan->get_topic().empty())
		server->reply_notopic(client, *chan);
	else
		server->reply_topic(client, *chan);
	return ;
}

static void	handle_topic(Server *server, Client& client, Command& cmd){
	if (!cmd.params.size()){
		server->send_numeric(client, ERR_NEEDMOREPARAMS, "TOPIC", "Not enough parameters");
		return ;
	}

	Channel *chan = server->find_channel(cmd.params[0]);
	if (!chan){
		server->send_numeric(client, ERR_NOSUCHCHANNEL, cmd.params[0], "No such channel");
		return ;
	}
	if (!chan->is_member(&client)){
		server->send_numeric(client, ERR_NOTONCHANNEL, cmd.params[0], "You're not on that channel");
		return ;
	}

	if (cmd.params.size() == 1){
		handle_show_topic(server,client, chan);
	}else if (cmd.params.size() == 2){
		handle_set_topic(server, client, cmd, chan);
	}
	else {
		server->send_numeric(client, ERR_UNKNOWNERROR, "TOPIC", "Invalid parameter size");
	}
	return ;
}

int Server::handle_channel_commands(Client &client, Command &cmd)
{
	if (cmd.name == "JOIN")
	{
		handle_join(this, client, cmd);
		return (1);
	}
	else if (cmd.name == "PRIVMSG")
	{
		handle_privmsg(this, client, cmd);
		return (1);
	}
	else if (cmd.name == "TOPIC"){
		handle_topic(this, client, cmd);
		return 1;
	}
	return (0);
}


