NAME    = minishell

CC      = gcc
CFLAGS  = -Wall -Wextra -Werror -g3

SRCS    = main.c \
          execution/signals.c \
          execution/clean.c \
          execution/convert_tab_list.c \
          execution/exec_builtin.c \
          execution/exec_cmd.c \
          execution/exec_cmd_utils.c \
          execution/exec_pipeline.c \
          execution/exec_pipeline_err.c \
          execution/exec_one_cmd.c \
          execution/execution.c \
          execution/find_path.c \
          execution/init_struct.c \
          execution/print_error.c \
          execution/redirections.c \
          execution/split_path.c \
          execution/utils.c \
          execution/builtin/cd.c \
          execution/builtin/convert_list_tab.c \
          execution/builtin/echo.c \
          execution/builtin/env.c \
          execution/builtin/exit.c \
          execution/builtin/export.c \
          execution/builtin/export_utils.c \
          execution/builtin/print_export.c \
          execution/builtin/pwd.c \
          execution/builtin/unset.c \
          execution/builtin/reset_env.c \
          execution/builtin/verif_name_var.c

OBJS    = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -lreadline -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -I execution/ -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re