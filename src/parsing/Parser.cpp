#include "Parser.hpp"

//PRIVMSG #sala :ola a todos	PRIVMSG, ["#sala", "ola a todos"]
Command parse_line(const std::string &line)
{
	Command cmd;
	size_t first_space = 0;
	size_t second_space = 0;
	if(!line.empty() && line[0] == ':')
	{
		first_space = line.find(' ');
		if (first_space == std::string::npos)
			return cmd;
	}
	size_t command_name = line.find_first_not_of(' ', first_space);
	if (command_name == std::string::npos)
		return cmd;
	else
	{
		second_space = line.find(' ', command_name);
		if (second_space == std::string::npos)
			second_space = line.size();
		cmd.name = line.substr(command_name, second_space - command_name);
	}
	for(int i = 0; cmd.name[i]; i++)
		(unsigned char)toupper(cmd.name[i]);

	
	
}