##
## EPITECH PROJECT, 2026
## gba-cartridge
## File description:
## Makefile
##

NAME = cartridge

SRC	= src/main.c \
	  src/commands.c \
	  src/header.c \
	  src/dump.c \
	  src/gen.c \
	  src/args.c \
	  src/rom.c

OBJ	= $(SRC:.c=.o)

CFLAGS = -Wall -Wextra -I include

ARM_CC = arm-none-eabi-gcc
ARM_OBJCOPY	= arm-none-eabi-objcopy
ARM_FLAGS = -mcpu=arm7tdmi -mlittle-endian -nostdlib -T boot/gba.ld

ELF	= test.elf
BIN	= test.bin
ROM	= test.gba

all: $(NAME)

$(NAME): $(OBJ)
	gcc -o $(NAME) $(OBJ)

rom: $(NAME)
	$(ARM_CC) $(ARM_FLAGS) -o $(ELF) boot/bootstrap.S
	$(ARM_OBJCOPY) -O binary $(ELF) $(BIN)
	./$(NAME) hdr gen -b $(BIN) -o $(ROM) $(if $(LOGO_ROM),-l "$(LOGO_ROM)",)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME) $(ELF) $(BIN) $(ROM)

re: fclean all

.PHONY: all rom clean fclean re
