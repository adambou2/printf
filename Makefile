NAME = libftprintf.a
SRCS =  ft_printf.c \
		ft_putptr.c ft_puthex.c ft_putstr.c ft_putchar.c \
		ft_putnbr.c ft_unsigned.c
OBJS = $(SRCS:.c=.o)
DEPS = ft_printf.h

CC = cc
AR = ar rcs
CFLAGS = -Wall -Wextra -Werror

all: $(NAME)

$(NAME): $(OBJS) 
	$(AR) $(NAME) $(OBJS)

%.o: %.c $(DEPS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re