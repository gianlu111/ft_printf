NAME = libftprintf.a
CC = cc
CFLAGS = -Wextra -Wall -Werror

SRCS = src/ft_printf_text_utils.c src/ft_printf_nbr_utils.c \
		src/ft_printf.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)

%.o: %.c ft_printf.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re