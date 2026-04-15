# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/03/24 00:00:00 by jlabrous          #+#    #+#              #
#    Updated: 2026/04/15 17:03:29 by lporrett         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

####################################################
### ARGUMENTS

NAME	= minishell
CC		= cc
CFLAGS	= -Wall -Wextra -Werror -I.
LDFLAGS	= -lreadline

####################################################
### SOURCES

SRC =	main.c \
		main_utils.c \
		handle.c \
		signals.c \
		\
		utils/get_next_line_utils.c \
		utils/get_next_line.c \
		utils/ctype.c \
		utils/string_access.c \
		utils/string_alloc.c \
		utils/convert.c \
		utils/put.c \
		utils/memory.c \
		\
		lexing/free.c \
		lexing/append.c \
		lexing/new.c \
		lexing/scan.c \
		lexing/lexer.c \
		lexing/error.c \
		\
		parsing/free.c \
		parsing/append.c \
		parsing/new.c \
		parsing/parser.c \
		parsing/error.c \
		\
		heredoc/collect.c \
		heredoc/read.c \
		heredoc/expand.c \
		heredoc/next_fd.c \
		\
		expansion/free.c \
		expansion/new.c \
		expansion/words.c \
		expansion/text.c \
		expansion/segment.c \
		expansion/argv.c \
		expansion/redir.c \
		expansion/expand.c \
		expansion/error.c \
		\
		redirection/redirections.c \
		\
		execution/clean.c \
		execution/convert_tab_list.c \
		execution/exec_builtin.c \
		execution/execve/exec_cmd.c \
		execution/execve/exec_cmd_utils.c \
		execution/exec_one_cmd.c \
		execution/exec_pipeline.c \
		execution/exec_pipeline_err.c \
		execution/execution.c \
		execution/execve/find_path.c \
		execution/init_struct.c \
		execution/print_error.c \
		execution/print_error_utils.c \
		execution/signals.c \
		execution/execve/split_path.c \
		\
		builtin/cd.c \
		builtin/echo.c \
		builtin/env.c \
		builtin/exit.c \
		builtin/export.c \
		builtin/export_utils.c \
		builtin/print_export.c \
		builtin/pwd.c \
		builtin/reset_env.c \
		builtin/unset.c \
		builtin/verif_name_var.c \
		builtin/print_error_builtin.c \
		builtin/convert_list_tab.c

OBJ		= $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LDFLAGS) -o $(NAME)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
