/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 17:02:55 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/19 17:02:55 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTION_H
# define EXECUTION_H

# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <fcntl.h>
# include <errno.h>
# include <signal.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <string.h>
# include <sys/wait.h>
# include <stdbool.h>

extern volatile sig_atomic_t	g_signal;

typedef enum e_operator_type
{
	OP_PIPE,
	OP_IN,
	OP_OUT,
	OP_HEREDOC,
	OP_APPEND
}	t_operator_type;

typedef struct s_redir
{
	t_operator_type	type;
	union
	{
		char	*target;
		int		fd;
	}	u_data;
	struct s_redir	*next;
}	t_redir;

typedef struct s_command
{
	char				**argv;
	t_redir				*redirs;
	struct s_command	*next;
}	t_command;

typedef struct s_env
{
	char			*name;
	char			*value;
	bool			exported;
	struct s_env	*next;
}	t_env;

// gestion des erreurs pour les redirections 
typedef enum e_syscall_kind
{
	SYSCALL_OPEN,
	SYSCALL_DUP2,
	SYSCALL_CLOSE, //enlever ?
	SYSCALL_PIPE, //enlever ?
	SYSCALL_EXECVE,
}	t_syscall_kind;

typedef enum e_redir_error_type
{
	REDIR_ERR_AMBIGUOUS,
	REDIR_ERR_IO,
	REDIR_ERR_NOMEM
}	t_redir_error_type;

typedef struct s_redir_error
{
	t_redir_error_type	type;
	union
	{
		int				redir_index;
		struct
		{
			int				redir_index;
			t_syscall_kind	syscall;
			int				err_no;
		}	s_io;
		int				err_no;
	};
}	t_redir_error;

// gestion des erreurs pour l'éxécution
typedef enum e_exec_error_type
{
	EXEC_ERR_CMD_NOT_FOUND,
	EXEC_ERR_NO_SUCH_FILE,
	EXEC_ERR_PERMISSION,
	EXEC_ERR_IS_DIR,
	EXEC_ERR_SYS,
	EXEC_ERR_NOMEM
}	t_exec_error_type;

typedef struct s_exec_error
{
	t_exec_error_type	type;
	union
	{
		int				cmd_index;
		struct
		{
			int				cmd_index;
			t_syscall_kind	syscall;
			int				err_no;
		}	s_sys;
		int				err_no;
	};
}	t_exec_error;

// mes structures d'execution
typedef struct s_path_state
{
	int	found_not_exec;
	int	saved_errno;
}	t_path_state;

typedef struct s_exec
{
	t_exec_error	*err;
	char			**envp;
	int				cmd_index;
}	t_exec;

typedef struct s_shell
{
	t_env	**env;
	int		last_status;
}	t_shell;

typedef struct s_pipeline_data
{
	t_command	*first_cmd;
	t_shell		*shell;
	int			pipefd[2];
	int			prev_fd;
	int			index;
	int			ret;
}	t_pipeline_data;


// signaux
void			signals_setup_mode_prompt(void);
void			signals_setup_mode_execution(void);
void			signals_setup_mode_child(void);

// init structure
void			init_err_exec(t_exec_error *err_exec);
void			init_err_redir(t_redir_error *err_redir);
void			init_pipeline_data(t_pipeline_data *data, t_command *cmd,
					t_shell *shell);

// print error
t_redir			*get_redir_index(t_command *cmd, int index);
void			print_redir_error(t_redir_error *err, t_command *cmd);
t_command		*get_exec_index(t_command *cmd, int index);
void			print_exec_error(t_exec_error *err, t_command *cmd);

// convert tab to list
char			*extract_name(char *arg);
char			*extract_value(char *arg);
t_env			*new_node(char *env_line);
void			add_back(t_env **env, t_env *new);
t_env			*convert_tab_to_list(char **envp);

// redirections
int				redirections(t_redir *redirs, t_redir_error *err_redir);

// builtin fonctions, faire un .h pour les builtins ? 
//cd
t_env			*new_env_node(char *name, char *value);
char			*get_env_value(t_env *env, char *str);
int				builtin_cd(char **argv, t_env **env);
//convert_list_tab
char			**convert_list_to_tab(t_env *env);
//echo
int				option_n(char *option);
int				builtin_echo(char **argv);
//env
int				builtin_env(char **argv, t_env *env);
//exit
int				is_numeric(char *str);
int				ft_atoi(const char *str);
int				builtin_exit(char **argv, t_shell *shell);
//export
char			**convert_list_export(t_env *env);
char			**sort_tab(char **tab);
void			print_export(char **tab);
void			set_exported(t_env *env, char *name);
void			add_line(t_env *env, char *name, char *value, char *equal);
void			replace_value_env(t_env *env, char *name, char *value);
int				add_export(char **argv, t_env *env);
int				builtin_export(char **argv, t_env **env);
//pwd
int				builtin_pwd(char **argv);
//unset
void			remove_node(t_env **env, char *name);
int				builtin_unset(char **argv, t_env **env);
//verif_name_var
int				is_letter(char a);
int				is_nb(char nb);
int				verif_name(char *arg);
int				verif_name_in_env(t_env *env, char *name);

// execution builtin
int				is_builtin(char *cmd);
int				execute_builtin(t_command *cmd, t_shell *shell);
int				exec_one_builtin_safety(t_command *cmd, t_shell *shell,
					t_redir_error *err_redir);

// split path
char			**split_path(const char *s);

// find path
char			**get_paths(char *const envp[]);
char			*join_path(const char *dir, const char *cmd);

// execution cmd
int				errno_to_bash_code(int err);
void			struct_err_execve(t_exec *struct_exec, int err);
int				exec(t_command *cmd, t_env *env, int cmd_index,
					t_exec_error *err);

// exec_pipeline
int				loop_pipeline(t_command *cmd, t_pipeline_data *data,
					t_redir_error *err_redir, t_exec_error *err_exec);

// exec_pipeline_err
void			err_dup2(t_exec_error *err_exec, t_pipeline_data *data,
					int err);
void			fork_err(t_command *cmd, t_pipeline_data *data);

// program 
int				program_principal(t_command *cmd, t_shell *shell);

// clean
void			free_env(t_env *env);
void			free_tab(char **tab);
void			free_redirs(t_redir *redirs);
void			free_command(t_command *cmd);

// utils
size_t			ft_strlen(const char *str);
int				ft_strcmp(const char *s1, const char *s2);
char			*ft_strchr(char *str, char c);
char			*ft_strdup(char *src);
char			*ft_strjoin(char *s1, char *s2);

#endif
