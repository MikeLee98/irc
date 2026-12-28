#include "RegistrationCommands.hpp"


static bool is_registration_command(Command& cmd){
    return (cmd.name == "PASS" || cmd.name == "NICK" || cmd.name == "USER" || cmd.name == "CAP");
}

bool    erroneus_nick(const std::string& nick){
    if (nick.empty()) return true;
    if (std::isdigit(nick[0])) return true;
    for (size_t i = 0 ; i < nick.size(); i++){
        if (!std::isalnum(nick[i])) return true;
    }
    return false;
}

static void    handle_pass(Server   *server, Client& client, Command& cmd, std::string& pass){
    if (cmd.name == "PASS"){
        if (client.get_auth_flag()) {
            server->send_numeric(client, ERR_ALREADYREGISTERED, "", "You may not reregister");
            return ;
        }
        if (cmd.params.size() != 1)
        {
            server->send_numeric(client, ERR_NEEDMOREPARAMS, "PASS", "Not enough parameters");
            return ;
        }
        if (cmd.params[0] != pass) {
            server->send_numeric(client, ERR_PASSWDMISMATCH, "", "Password incorrect");
            client.set_discon_flag(true);
            return ;
        }
        client.set_auth_flag(true);
    }
    return ;
}

static void handle_nick(Server *server, Client& client, Command& cmd)
{
    if (cmd.name == "NICK"){
        if (!cmd.params.size() || cmd.params[0].size() == 0)
            server->send_numeric(client, ERR_NONICKNAMEGIVEN, "", "No nickname given");
        else if (erroneus_nick(cmd.params[0]))
            server->send_numeric(client, ERR_ERRONEUSNICKNAME, cmd.params[0], "Erroneus nickname - alphabets and digits allowed only");
        else if (server->client_nick_taken(cmd.params[0]))
            server->send_numeric(client, ERR_NICKNAMEINUSE, cmd.params[0], "Nickname is already in use");
        else
        {
            if (client.get_regist_flag()){
                server->broadcast_message(client, "NICK", cmd.params[0]);
            }
            client.set_nickname(cmd.params[0]);
            if (!client.get_username().empty()) client.set_regist_flag(true);
        }
    }
    return ;
}

static void handle_user(Server *server, Client& client, Command& cmd)
{
    if (cmd.name == "USER"){
        if (!client.get_username().empty() && !client.get_realname().empty()) {
            server->send_numeric(client, ERR_ALREADYREGISTERED, "", "You may not reregister");
            return ;
        }
        if (cmd.params.size() != 4 || cmd.params[0].empty() || cmd.params[3].empty())
        {
            server->send_numeric(client, ERR_NEEDMOREPARAMS, "USER", "Not enough parameters");
            return ;
        }
        client.set_username(cmd.params[0]);
        client.set_realname(cmd.params[3]);
        if (!client.get_nickname().empty()) client.set_regist_flag(true);
    }
    return ;
}

int Server::handle_client_registration(Client& client, Command& cmd){
    if (!is_registration_command(cmd)) return 0;
    bool registered = client.get_auth_flag() && client.get_regist_flag();
    if (cmd.name == "NICK")
        handle_nick(this, client, cmd);
    else if (registered)
        send_numeric(client, ERR_ALREADYREGISTERED, "", "You may not reregister");
    else if (cmd.name == "PASS")
        handle_pass(this, client, cmd, this->_password);
    else if (cmd.name == "USER")
        handle_user(this, client, cmd);
    if (!registered && client.get_auth_flag() && client.get_regist_flag()){
        // send welcome message.
		this->reply_client_registration(client);
    }
    return 1;
}
// nick!user@localhost
