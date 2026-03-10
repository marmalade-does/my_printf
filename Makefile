LIB = ar rcs
RM = rm -f
CC = gcc
FLAGS = -Wall -Wextra -Werror
NAME = libftprintf.a
F_SRC = ft_printf.c print_types.c print_hexptry.c
F_BONUS_SRC = ft_printf_bonus.c parse_format_bonus.c fmt_str_bonus.c \
	fmt_num_bonus.c fmt_hex_bonus.c utils_bonus.c

SRC = $(addprefix src/, $(F_SRC))
BONUS_SRC = $(addprefix bonus_src/, $(F_BONUS_SRC))

OBJ_DIR = obj
OBJ = $(SRC:%.c=$(OBJ_DIR)/%.o)
BONUS_OBJ = $(BONUS_SRC:%.c=$(OBJ_DIR)/%.o)

INCLUDE = includes/ft_printf.h
BONUS_INCLUDE = bonus_src/ft_printf_bonus.h


all: $(NAME)

$(NAME): $(OBJ)
	$(LIB) $(NAME) $(OBJ)

bonus: .bonus

.bonus: $(BONUS_OBJ)
	$(LIB) $(NAME) $(BONUS_OBJ)
	@touch .bonus

$(OBJ_DIR)/src/%.o: src/%.c $(INCLUDE) Makefile
	@mkdir -p $(dir $@)
	$(CC) $(FLAGS) -c -o $@ $<

$(OBJ_DIR)/bonus_src/%.o: bonus_src/%.c $(BONUS_INCLUDE) Makefile
	@mkdir -p $(dir $@)
	$(CC) $(FLAGS) -c -o $@ $<

clean:
	$(RM) -r $(OBJ_DIR)
	$(RM) .bonus

fclean: clean
	$(RM) $(NAME)
	@echo ""
	@echo "    ✨✨✨✨✨✨✨✨✨"
	@echo "          (っ˘̩╭╮˘̩)っ"
	@echo "    ━━━━━━━━━━━━━━━━━━━━━"
	@echo "    → YOU REMADE EVERYTHING!"
	@echo "    ━━━━━━━━━━━━━━━━━━━━━"
	@echo "           (✿◠‿◠)"
	@echo "    ✨✨✨✨✨✨✨✨✨"
	@echo ""

re: fclean all

.PHONY: all bonus clean fclean re
