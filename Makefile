NAME = randteamgen

SRC_DIR = src
OBJ_DIR = obj

CC = c++
CFLAGS = -Wall -Wextra -Werror -pedantic-errors -std=c++23

ifeq ($(DEBUG), TRUE)
	CFLAGS += -g -D DEBUG=1 #-fsanitize=address
endif

SRC = main.cpp

OBJ = $(SRC:%.cpp=${OBJ_DIR}/%.o)
DEP = $(SRC:%.cpp=${OBJ_DIR}/%.d)

all: $(NAME)

$(NAME): Makefile $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

$(OBJ): $(OBJ_DIR)%.o: ${SRC_DIR}%.cpp
	mkdir -p $(@D)
	mkdir -p outputs
	$(CC) $(CFLAGS) -MMD -c $< -o $@
-include $(DEP)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

debug:
	make DEBUG=TRUE

.PHONY: all clean fclean re debug debug_run run
