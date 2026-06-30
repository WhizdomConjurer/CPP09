#ifndef RPN_HPP
# define RPN_HPP

# include <stack>
# include <string>
# include <stdexcept>

class RPN
{
private:
	std::stack<int> _stack;

	bool	_isNumber(const std::string &token) const;
	bool	_isOperator(const std::string &token) const;
	void	_applyOperator(char op);

public:
	RPN();
	RPN(const std::string &expression);
	RPN(const RPN &other);
	RPN &operator=(const RPN &other);
	~RPN();

	int	getResult() const;
};

#endif
