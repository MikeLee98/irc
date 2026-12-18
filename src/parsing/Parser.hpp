#ifndef PARSER_HPP
#define PARSER_HPP

#include <string>
#include <vector>

struct Command
{
	std::string					name;
	std::vector<std::string>	params;
};

Command parse_line(const std::string &line);

#endif