SRCS =	ft_bonus_dot.c ft_bonus_dot2.c ft_bonus_dot3.c ft_bonus_utils.c ft_bonus_utils2.c \
	   ft_bonus_main.c ft_bonus_main2.c ft_printf.c ft_bonus_fw.c ft_bonus_fw2.c ft_bonus_0.c \
	   ft_bonus_m.c


OBJS = ${SRCS:.c=.o}
NAME = libftprintf.a
LIBC = ar rcs
CC = cc
RM = rm -f
CFLAGS = -Wall -Wextra -Werror

${NAME}: ${OBJS}
	${LIBC} ${NAME} ${OBJS}

all: ${NAME}

clean:
	${RM} ${OBJS}

bonus: all

fclean: clean
	${RM} ${NAME}

re: fclean all

.PHONY : all clean fclean re
