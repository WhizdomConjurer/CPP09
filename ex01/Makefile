NAME     := RPN
CXX      := c++
CXXFLAGS := -Wall -Wextra -Werror -std=c++98

SRC := main.cpp \
	   RPN.cpp
OBJ := $(SRC:.cpp=.o)

GRN := \033[32m
YEL := \033[33m
RED := \033[31m
BLU := \033[34m
RST := \033[0m

all: $(NAME)

$(NAME): $(OBJ)
	@echo "$(BLU)[Link]$(RST) $@"
	@$(CXX) $(CXXFLAGS) -o $@ $^
	@echo "$(GRN)[OK]$(RST) Build complete -> ./$(NAME)"

%.o: %.cpp RPN.hpp
	@echo "$(YEL)[Compile]$(RST) $<"
	@$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	@rm -f $(OBJ)
	@echo "$(RED)[Clean]$(RST) object files removed"

fclean: clean
	@rm -f $(NAME)
	@echo "$(RED)[Clean]$(RST) binary removed"

re: fclean all

test: all
	@printf "\n$(BLU)Valid tests$(RST)\n"
	@./$(NAME) "8 9 * 9 - 9 - 9 - 4 - 1 +"
	@./$(NAME) "7 7 * 7 -"
	@./$(NAME) "1 2 * 2 / 2 * 2 4 - +"
	@./$(NAME) "5 1 2 + 4 * + 3 -"
	@printf "\n$(BLU)Error tests$(RST)\n"
	@./$(NAME) "(1 + 1)" || true
	@./$(NAME) "1 +" || true
	@./$(NAME) "1 2 3 +" || true
	@./$(NAME) "4 0 /" || true
	@./$(NAME) "10 2 +" || true

.PHONY: all clean fclean re test
