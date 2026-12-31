#include "ChannelCommands.hpp"
#include "Server.hpp"
#include "Channel.hpp"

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

//Parameters: <channel>{,<channel>} [<reason>]
static void handle_part(Server *server, Client& client, Command& cmd)
{
	if(cmd.params.empty())
	{
		server->send_numeric(client, ERR_NEEDMOREPARAMS, "PART", "Not enough parameters");
		return;
	}
	const std::string &target = cmd.params[0];
	Channel *chan = server->find_channel(target);
	if(!chan)
	{
		server->send_numeric(client, ERR_NOSUCHCHANNEL, cmd.params[0], "No such channel");
		return;
	}
	if(!chan->is_member(&client))
	{
		server->send_numeric(client, ERR_NOTONCHANNEL, cmd.params[0], "You're not on that channel");
		return;
	}
	std::string msg = client.get_prefix() + " PART " + chan->get_name();
	if (cmd.params.size() > 1 && !cmd.params[1].empty())
		msg += " :" + cmd.params[1];
	chan->broadcast_msg(*server, msg, NULL);
	chan->remove_member(&client);
	if(chan->is_empty())
		server->remove_channel(chan);
}

// TOPIC #channame topic
static void	handle_set_topic(Server *server, Client& client, Command& cmd, Channel *chan){
	if (chan->is_topic_restricted() && !chan->is_admin(&client))
	{
		server->send_numeric(client, ERR_CHANOPRIVSNEEDED, cmd.params[0], "You are not channel operator");
		return ;
	}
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

bool	is_valid_flag(char c){
	return (c == 'i' || c == 't' || c == 'k' || c == 'o' || c == 'l');
}

static void	update_invite(Server *server, Client& client, Channel *channel, const std::string flag){
	if (flag[0] == '+')
	{
		if (channel->is_invite_only()) return ;
		channel->set_invite_only(true);
	}
	else
	{
		if (!channel->is_invite_only())	 return ;
		channel->set_invite_only(false);
	}
	std::string msg;
	msg = client.get_prefix() + " MODE " + channel->get_name() + " " + flag;
	channel->broadcast_msg(*server, msg, NULL);
	return ;
}

static void	update_password(Server *server, Client& client, Channel *channel, std::string& flag, const std::string& password){
	if (password.empty()){
		server->send_numeric(client, ERR_NEEDMOREPARAMS, "MODE", ":Missing password");
		return ;
	}
	if (channel->is_pass_protected()){
		if (password != channel->get_pass()) {
			server->send_numeric(client, ERR_NEEDMOREPARAMS, "MODE", ":Invalid password");
			return ;
		}
	}
	std::string msg;
	if (flag[0] == '-'){
		if (!channel->is_pass_protected()) return ;
		channel->set_pass("", false);
		msg = client.get_prefix() + " MODE " + channel->get_name() + " -k";
	}
	if (flag[0] == '+'){
		if (channel->is_pass_protected()) {
			msg = ":localhost PRIVMSG " + client.get_nickname() + " :Channel key is already set";
			server->send_to_client(client, msg);
			return ;
		}
		channel->set_pass(password, true);
		msg = client.get_prefix() + " MODE " + channel->get_name() + " +k " + password;
	}
	channel->broadcast_msg(*server, msg, NULL);
	return ;
}

static void	update_topic_mode(Server *server, Client& client, Channel *channel, const std::string& flag)
{
	bool state;
	if (flag[0] == '-'){
		if (!channel->is_topic_restricted()) return ;
		state = false;
	}
	if (flag[0] == '+') {
		if (channel->is_topic_restricted()) return ;
		state = true;
	}
	channel->set_topic_restricted(state);
	std::string msg = client.get_prefix() + " MODE " + channel->get_name() + " " + flag;
	channel->broadcast_msg(*server, msg, NULL);
	return ;
}

static void	update_operator(Server *server, Client& client, Channel *channel, std::string& flag, std::string& param)
{
	Client *newadmin = channel->find_client_by_nick(param);
	if (!newadmin)
	{
		std::string msg_param = param + " " + channel->get_name();
		server->send_numeric(client, ERR_USERNOTINCHANNEL, msg_param, "They are not on the channel!"); 
		return ;
	}
	if (flag[0] == '-')
	{
		if (!channel->is_admin(newadmin)) return ;
		channel->remove_admin(newadmin);
	}
	if (flag[0] == '+')
	{
		if (channel->is_admin(newadmin)) return ;
		channel->add_admin(newadmin);
	}
	std::string msg = client.get_prefix() + " MODE " + channel->get_name() + " " + flag + " " + param;
	channel->broadcast_msg(*server, msg, NULL);
}

#include <iostream> //delete later
static int handle_mode_commands(Server* server, Client& client, Channel *channel, std::string& flag, std::string& param){

	std::cout << "Flag: " << flag << " : params: " << param << std::endl; //delete later 
	if (flag[1] == 'i'){
		update_invite(server, client, channel, flag);
		return 0;
	}
	if (flag[1] == 'k'){
		update_password(server, client, channel, flag, param);
		return 1;
	}
	if (flag[1] == 't'){
		update_topic_mode(server, client, channel, flag);
		return 0;
	}
	if (flag[1] == 'o'){
		update_operator(server, client, channel, flag, param);
		return 1;
	}
	return 0;
}

static void	handle_modestring(Server* server, Client& client, Command& cmd, Channel *channel){
	if (cmd.params.size() < 2) return ;
	std::string& flags = cmd.params[1];
	char op = '+';
	size_t	m_pidx = 2;
	std::string param;
	for (size_t i = 0; i < flags.size();i++){
		if (flags[i] == '+' || flags[i] == '-') op = flags[i];
		if (is_valid_flag(flags[i])){
			if (m_pidx < cmd.params.size())
				param = cmd.params[m_pidx];
			else
				param = "";
			std::string flag;
			flag = flag + op + flags[i];
			std::cout << "flag: " << flag << std::endl;
			m_pidx += handle_mode_commands(server, client, channel, flag, param);
		}

	}
}

static void	handle_mode(Server* server, Client& client, Command& cmd){
	if (!cmd.params.size() || !cmd.params[0].size()){
		//Mode Not enough parameters.
		server->send_numeric(client, ERR_NEEDMOREPARAMS, "MODE", "Need more parameters");
		return ;
	}
 	if (cmd.params[0][0] != '#' && cmd.params[0][0] != '&'){
		std::string param = "MODE " + cmd.params[0]; 
		server->send_numeric(client, ERR_UNKNOWNERROR, param, "This server does not support user modes.");
		return ;
	}
	Channel *chan = server->find_channel(cmd.params[0]);
	if (!chan){
		// ERR_NOSUCHCHANNEL
		server->send_numeric(client, ERR_NOSUCHCHANNEL, cmd.params[0], "No such channel");
		return ;
	}	
	if (cmd.params.size() == 1){
		// if channel exists -> return 
		/*
			Channel # modes: +ptnk [car] (car = channel key its optional)
			Channel # created on Fri Dec 25 15:05:25 2026
		*/
	}
	if (!chan->is_admin(&client)){
		server->send_numeric(client, ERR_CHANOPRIVSNEEDED, chan->get_name(), "You're not channel operator");
		return ;
	}
	handle_modestring(server, client, cmd, chan);
	return ;
}

//Parameters: [<reason>]
static void handle_quit(Server *server, Client& client, Command& cmd)
{
	std::string reason = "Client Quit";
	if (!cmd.params.empty() && !cmd.params[0].empty())
		reason = cmd.params[0];
	std::string msg = client.get_prefix() + " QUIT :" + reason;
	server->notify_channel_peers(client, msg);
	server->remove_client_from_channels(client);
	server->send_to_client(client, "ERROR :Closing link");
	client.set_discon_flag(true);
	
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
	else if (cmd.name == "PART")
	{
		handle_part(this, client, cmd);
		return (1);
	}
	else if (cmd.name == "TOPIC"){
		handle_topic(this, client, cmd);
		return 1;
	}
	else if (cmd.name == "MODE"){
		handle_mode(this, client, cmd);
		return 1;
	}
	else if(cmd.name == "QUIT")
	{
		handle_quit(this, client, cmd);
		return 1;
	}
	return (0);
}
