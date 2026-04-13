/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 17:02:55 by lporrett          #+#    #+#             */
/*   Updated: 2026/04/13 17:34:29 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTION_H
# define EXECUTION_H

# include <sys/wait.h>
# include <string.h>
# include <limits.h>
# include <termios.h>
# include <readline/readline.h>
# include <readline/history.h>
# include "../redirection/redirection.h"

typedef t_exp_command	t_command;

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
		int	cmd_index;
		struct
		{
			int				cmd_index;
			t_syscall_kind	syscall;
			int				err_no;
		}	s_sys;
		int	err_no;
	};
}	t_exec_error;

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

typedef struct s_pipeline_data
{
	t_command	*first_cmd;
	t_shell		*shell;
	int			pipefd[2];
	int			prev_fd;
	int			index;
	int			ret;
}	t_pipeline_data;

/* --- SIGNALS --- */

void		signals_setup_mode_prompt(void);
void		signals_setup_mode_execution(void);
void		signals_setup_mode_child(void);

/* --- INIT --- */

void		init_err_exec(t_exec_error *err_exec);
void		init_err_redir(t_redir_error *err_redir);
void		init_pipeline_data(t_pipeline_data *data, t_command *cmd,
				t_shell *shell);

/* --- ENV CONVERSION (convert_tab_list.c) --- */

char		*extract_name(char *arg);
char		*extract_value(char *arg);
t_env		*new_node(char *env_line);
void		add_back(t_env **env, t_env *new);
t_env		*convert_tab_to_list(char **envp);

/* --- ENV HELPERS (builtin/reset_env.c + builtin/verif_name_var.c) --- */

t_env		*new_env_node(char *name, char *value);
char		*get_env_value(t_env *env, char *str);
void		replace_value_env(t_env *env, char *name, char *value);
int			verif_name_in_env(t_env *env, char *name);
int			verif_name(char *arg);

/* --- LIST <-> TAB CONVERSION (builtin/convert_list_tab.c) --- */

char		**convert_list_to_tab_for_env(t_env *env);
char		**convert_list_to_tab_for_export(t_env *env);

/* --- CLEAN (clean.c) --- */

void		free_env(t_env *env);
void		free_tab(char **tab);
void		clean_child_with_exit(t_command *cmd, t_shell *shell, int code);

/* --- PATH (find_path.c + split_path.c) --- */

char		**get_paths(char *const envp[]);
char		*join_path(const char *dir, const char *cmd);
char		**split_path(const char *s);

/* --- ERROR PRINT (print_error.c) --- */

t_redir		*get_redir_index(t_command *cmd, int index);
void		print_redir_error(t_redir_error *err, t_command *cmd);
t_command	*get_exec_index(t_command *cmd, int index);
void		print_exec_error(t_exec_error *err, t_command *cmd);

/* --- ERROR PRINT (print_error_utils.c) --- */
void		print_error(char *cmd, char *dossier, int err, char *error);

/* --- EXEC CMD (exec_cmd.c + exec_cmd_utils.c) --- */

int			errno_to_bash_code(int err);
void		struct_err_execve(t_exec *struct_exec, int err);
int			exec(t_command *cmd, t_env *env, int cmd_index,
				t_exec_error *err);

/* --- EXEC BUILTIN (exec_builtin.c) --- */

int			is_builtin(char *cmd);
int			execute_builtin(t_command *cmd, t_shell *shell);
int			redir_fd(int saved_stdout, int saved_stdin,
				t_redir_error *err_redir, t_command *cmd);
int			exec_one_builtin_safety(t_command *cmd, t_shell *shell,
				t_redir_error *err_redir);

/* --- PIPELINE (exec_pipeline.c + exec_pipeline_err.c + exec_one_cmd.c) --- */

int			loop_pipeline(t_command *cmd, t_pipeline_data *data,
				t_redir_error *err_redir, t_exec_error *err_exec);

void		err_dup2(t_exec_error *err_exec, t_pipeline_data *data, int err);
void		fork_err(t_command *cmd, t_pipeline_data *data);
void		no_argv_with_redirs_pipeline(t_command *cmd,
				t_redir_error *err_redir, t_pipeline_data *data);

/* --- EXEC ONE CMD --- */

int			wait_one_child(pid_t pid);
void		process_one_child(t_command *cmd, t_redir_error *err_redir,
				t_exec_error *err_exec, t_shell *shell);
int			exec_one_redirection(t_command *cmd, t_redir_error *err_redir);
int			no_argv_with_redirs_one_cmd(t_command *cmd,
				t_redir_error *err_redir);

/* --- MAIN EXECUTION ENTRY (execution.c) --- */

int			program_principal(t_command *cmd, t_shell *shell);

#endif
