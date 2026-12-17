#include "Parser.hpp"

//PRIVMSG #sala :ola a todos	PRIVMSG, ["#sala", "ola a todos"]
Command parse_line(const std::string &line)
{
	Command cmd;
	size_t pos = 0;
	if(!line.empty() && line[0] == ':')
	{
		pos = line.find(' ');
		if (pos == std::string::npos)
			return cmd;
	}
	size_t cmd_start = line.find_first_not_of(' ', pos);
	if (cmd_start == std::string::npos)
		return cmd;
	size_t cmd_end = line.find(' ', cmd_start);
	if (cmd_end == std::string::npos)
		cmd_end = line.size();
	cmd.name = line.substr(cmd_start, cmd_end - cmd_start);
	for (size_t i = 0; i < cmd.name.size(); i++)
		cmd.name[i] = static_cast<char>(toupper(static_cast<unsigned char>(cmd.name[i])));
	pos = cmd_end;
	while(true)
	{
		size_t param_start = line.find_first_not_of(' ', pos);
		if (param_start == std::string::npos)
			return cmd;
		if (line[param_start] == ':')
		{
			cmd.params.push_back(line.substr(param_start + 1));
			return (cmd);
		}
		size_t param_end = line.find(' ', param_start);
		if (param_end == std::string::npos)
			param_end = line.size();
		cmd.params.push_back(line.substr(param_start, param_end - param_start));
		pos = param_end;
	}

	return cmd;
	
}