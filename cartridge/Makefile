##
## EPITECH PROJECT, 2026
## gba-cartridge
## File description:
## Makefile
##

NAME = cartridge

SRC	= src/main.c \
	  src/header.c \
	  src/dump.c

OBJ	= $(SRC:.c=.o)

CFLAGS = -Wall -Wextra -I include

all: $(NAME)

$(NAME): $(OBJ)
	gcc -o $(NAME) $(OBJ)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
