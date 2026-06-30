# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: reriebsc <reriebsc@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/06/30 10:23:30 by reriebsc          #+#    #+#              #
#    Updated: 2026/06/30 10:40:24 by reriebsc         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME     := bitcoinexchange
CXX      := c++
# Du kannst hier auf c++17 umschalten:  make STD=c++17
STD      ?= c++98
CXXFLAGS := -Wall -Wextra -Werror -std=$(STD)

SRC := main.cpp\
	   BitcoinExchange.cpp\
			
OBJ := $(SRC:.cpp=.o)

# Farben
GRN := \033[32m
YEL := \033[33m
RED := \033[31m
BLU := \033[34m
RST := \033[0m

all: $(NAME)

$(NAME): $(OBJ)
	@echo "$(BLU)[Link]$(RST) $@"
	@$(CXX) $(CXXFLAGS) -o $@ $^
	@echo "$(GRN)[OK]$(RST) Build complete → ./$(NAME)"

%.o: %.cpp easyfind.hpp
	@echo "$(YEL)[Compile]$(RST) $<"
	@$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	@rm -f $(OBJ)
	@echo "$(RED)[Clean]$(RST) object files removed"

fclean: clean
	@rm -f $(NAME)
	@echo "$(RED)[Clean]$(RST) binary removed"

re: fclean all