#include "Parser.hpp"
#include <iostream>

static void test(const std::string &line)
{
	Command cmd = parse_line(line);

	std::cout << "Linha: [" << line << "]" << std::endl;
	std::cout << "  name:   [" << cmd.name << "]" << std::endl;
	for (size_t i = 0; i < cmd.params.size(); i++)
		std::cout << "  param " << i << ": [" << cmd.params[i] << "]" << std::endl;
	std::cout << std::endl;
}

int main()
{
	test("PRIVMSG #sala :ola a todos");
	test("nick ana");
	test(":ana!a@h JOIN #x");
	test("JOIN   #a   ");
	test("PRIVMSG #sala :");
	test("TOPIC #s :a : b");
	test("QUIT");
	test("");
	test(":so_origem");
	return (0);
}