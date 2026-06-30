#include "RPN.hpp"
#include <iostream>

#define C_RESET "\033[0m"
#define C_RED   "\033[31m"
#define C_GREEN "\033[32m"
#define C_BOLD  "\033[1m"

static void printUsage(void)
{
	std::cerr << C_BOLD << "Usage: " << C_RESET
		<< "./RPN \"<reverse polish expression>\"" << std::endl;
}

int main(int argc, char **argv)
{
	if (argc != 2)
	{
		printUsage();
		return (1);
	}
	try
	{
		RPN rpn(argv[1]);
		std::cout << C_GREEN << rpn.getResult() << C_RESET << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cerr << C_RED << e.what() << C_RESET << std::endl;
		return (1);
	}
	return (0);
}
