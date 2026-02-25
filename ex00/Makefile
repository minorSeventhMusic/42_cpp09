# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: cbotel <cbotel@student.42berlin.de>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/01/26 16:52:11 by cbotel            #+#    #+#              #
#    Updated: 2026/01/26 16:52:42 by cbotel           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# ===============================
#          CONFIGURATION
# ===============================

CXX         = c++
CXXFLAGS    = -Wall -Wextra -Werror -std=c++98
RM          = rm -rf

# --- Project name ---
NAME        = btc

# --- Directories ---
SRC_DIR     = src
INC_DIR     = include
OBJ_DIR     = objs

# --- Source files ---
SRC_FILES   = main.cpp \
				BitcoinExchange.cpp

SRC         = $(addprefix $(SRC_DIR)/, $(SRC_FILES))
OBJS        = $(addprefix $(OBJ_DIR)/, $(SRC_FILES:.cpp=.o))

# --- Colors ---
RED         = \033[31m
GREEN       = \033[32m
YELLOW      = \033[33m
RESET       = \033[0m

# ===============================
#          BUILD TARGETS
# ===============================

all: $(NAME)

$(NAME): $(OBJS)
	@echo "$(YELLOW)Linking $(NAME)...$(RESET)"
	@$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)
	@echo "$(GREEN)Build successful!$(RESET)"
	@echo "$(GREEN)run ./$(NAME) to test...$(RESET)"

# --- Compile object files ---
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(OBJ_DIR)
	@echo "$(YELLOW)Compiling $<...$(RESET)"
	@$(CXX) $(CXXFLAGS) -I$(INC_DIR) -c $< -o $@

# --- Cleaning ---
clean:
	@echo "$(YELLOW)Cleaning object files...$(RESET)"
	@$(RM) $(OBJ_DIR)

fclean: clean
	@echo "$(YELLOW)Removing executable...$(RESET)"
	@$(RM) $(NAME)

re: fclean all
