#include "RPN.hpp"
#include <sstream>

RPN::RPN()
{
}

RPN::RPN(const std::string &expression)
{
	std::stringstream	ss(expression);
	std::string		token;

	while (ss >> token)
	{
		if (_isNumber(token))
			_stack.push(token[0] - '0');
		else if (_isOperator(token))
			_applyOperator(token[0]);
		else
			throw std::runtime_error("Error");
	}
	if (_stack.size() != 1)
		throw std::runtime_error("Error");
}

RPN::RPN(const RPN &other)
{
	*this = other;
}

RPN &RPN::operator=(const RPN &other)
{
	if (this != &other)
		_stack = other._stack;
	return (*this);
}

RPN::~RPN()
{
}

int RPN::getResult() const
{
	if (_stack.size() != 1)
		throw std::runtime_error("Error");
	return (_stack.top());
}

bool RPN::_isNumber(const std::string &token) const
{
	return (token.length() == 1 && token[0] >= '0' && token[0] <= '9');
}

bool RPN::_isOperator(const std::string &token) const
{
	return (token.length() == 1
		&& (token[0] == '+' || token[0] == '-'
			|| token[0] == '*' || token[0] == '/'));
}

void RPN::_applyOperator(char op)
{
	int	a;
	int	b;

	if (_stack.size() < 2)
		throw std::runtime_error("Error");
	b = _stack.top();
	_stack.pop();
	a = _stack.top();
	_stack.pop();
	if (op == '+')
		_stack.push(a + b);
	else if (op == '-')
		_stack.push(a - b);
	else if (op == '*')
		_stack.push(a * b);
	else if (op == '/')
	{
		if (b == 0)
			throw std::runtime_error("Error");
		_stack.push(a / b);
	}
}
