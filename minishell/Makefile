############################################
## ARGUMENTS

NAME	= minishell
CC		= cc
CFLAGS	= -Wall -Wextra -Werror

############################################
 ## DIRECTORIES

LIBFT_DIR	= libft
INCLUDE_DIR	= include

############################################
## SOURCES

SRCS	= srcs/read.c \
		srcs/command.c \
		srcs/utils.c

OBJS	= $(SRCS:.c=.o)

############################################
## INCLUDES

INCLUDES	= -I$(LIBFT_DIR) -I$(INCLUDE_DIR)
LIBFT		= -L$(LIBFT_DIR) -lft

############################################
## RULES

all : lib $(NAME)

lib:
	make -C $(LIBFT_DIR)

$(NAME) : $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

%.o:%.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)
	make -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME)
	make -C $(LIBFT_DIR) fclean


re: fclean all

.PHONY: all clean fclean re
