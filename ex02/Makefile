# **************************************************************************** #
#                                                                              #
#    PmergeMe                                                                  #
#                                                                              #
# **************************************************************************** #

NAME     := PmergeMe
CXX      := c++
STD      ?= c++98
CXXFLAGS := -Wall -Wextra -Werror -std=$(STD)

SRC := main.cpp \
       PmergeMe.cpp

OBJ := $(SRC:.cpp=.o)

# Terminal colors for readable build/test output
GRN := \033[32m
YEL := \033[33m
RED := \033[31m
BLU := \033[34m
CYN := \033[36m
RST := \033[0m

all: $(NAME)

$(NAME): $(OBJ)
	@echo "$(BLU)[Link]$(RST) $@"
	@$(CXX) $(CXXFLAGS) -o $@ $^
	@echo "$(GRN)[OK]$(RST) Build complete → ./$(NAME)"

%.o: %.cpp PmergeMe.hpp Makefile
	@echo "$(YEL)[Compile]$(RST) $<"
	@$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	@rm -f $(OBJ)
	@echo "$(RED)[Clean]$(RST) object files removed"

fclean: clean
	@rm -f $(NAME)
	@echo "$(RED)[Clean]$(RST) binary removed"

re: fclean all

# Manual tests with colored section headers.
test: all
	@echo "$(CYN)\n[Test] small odd input$(RST)"
	@./$(NAME) 3 5 9 7 4
	@echo "$(CYN)\n[Test] already sorted$(RST)"
	@./$(NAME) 1 2 3 4 5
	@echo "$(CYN)\n[Test] reverse sorted$(RST)"
	@./$(NAME) 9 8 7 6 5 4 3 2 1
	@echo "$(CYN)\n[Test] duplicates$(RST)"
	@./$(NAME) 4 2 4 1 3 2
	@echo "$(CYN)\n[Test] 3000 numbers$(RST)"
	@./$(NAME) $$(shuf -i 1-100000 -n 3000 | tr '\n' ' ')

# Error tests are expected to fail, therefore the shell command uses || true.
test-error: all
	@echo "$(CYN)\n[Test Error] negative number$(RST)"
	@./$(NAME) -1 2 || true
	@echo "$(CYN)\n[Test Error] non numeric$(RST)"
	@./$(NAME) 1 abc 3 || true
	@echo "$(CYN)\n[Test Error] integer overflow$(RST)"
	@./$(NAME) 2147483648 || true
	@echo "$(CYN)\n[Test Error] no arguments$(RST)"
	@./$(NAME) || true

.PHONY: all clean fclean re test test-error
