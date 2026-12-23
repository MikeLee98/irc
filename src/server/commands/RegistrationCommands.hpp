
#pragma once
#include "Server.hpp"
#include "Parser.hpp"
#include "Client.hpp"

// PASSWORD ERRORS
#define ERR_NEEDMOREPARAMS 461
#define ERR_ALREADYREGISTERED 462
#define ERR_PASSWDMISMATCH 464

// NICK ERRORS
#define ERR_NONICKNAMEGIVEN 431
#define ERR_ERRONEUSNICKNAME 432
#define ERR_NICKNAMEINUSE 433
#define ERR_NICKCOLLISION 436 //unimplemented - multi server nick name colision