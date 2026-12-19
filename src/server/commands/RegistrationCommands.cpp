#include "RegistrationCommands.hpp"


static bool is_registration_command(Command& cmd){
    return (cmd.name == "PASS" || cmd.name == "NICK" || cmd.name == "USER" || cmd.name == "CAP");
}

int Server::handle_client_registration(Client& client, Command& cmd){ 
    if (!is_registration_command(cmd)) return 0;
    if (client.get_auth_flag() && client.get_regist_flag()) {
        send_numeric(client, ERR_ALREADYREGISTERED, "You may not reregister");
        return 1;
    }
    if (!client.get_auth_flag() && cmd.name == "PASS"){
        if (cmd.params.size() != 1)
            send_numeric(client, ERR_NEEDMOREPARAMS, "Not enough parameters");
        else if (cmd.params[0] != this->_password) {
            send_numeric(client, ERR_PASSWDMISMATCH, "Password incorrect");
            client.set_discon_flag(true);
            return 1;
        }
        return 1;
    }
    if (!client.get_regist_flag()){
        if (cmd.name == "NICK"){
            //if (cmd.params.size() != )
        }
    }
//    if (cmd.name == "PASS")
    return 0;
}