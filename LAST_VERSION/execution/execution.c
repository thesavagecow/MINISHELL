/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/13 18:15:49 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/28 12:20:50 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"
#include "../builtin/builtin.h"

static int	add_var_local(t_env **env, char *str)
{
	t_env	*new;
	char	*name;
	char	*value;

	name = extract_name(str);
	new = NULL;
	if (!name)
		return (1);
	value = extract_value(str);
	if (!value)
		return (free(name), 1);
	if (!verif_name(name))
		return (fprintf(stderr, "minishell: %s: command not found\n", name),
			free(value), free(name), 127);
	if (get_env_value(*env, name))
		replace_value_env(*env, name, value);
	else
	{
		new = new_env_node(name, value);
		if (!new)
			return (free(name), free(value), 1);
		new->exported = false;
		add_back(env, new);
	}
	return (free(name), free(value), 0);
}

int	exec_one_redirection(t_command *cmd, t_redir_error *err_redir)
{
	int	saved_stdout;
	int	saved_stdin;

	saved_stdout = dup(STDOUT_FILENO);
	saved_stdin = dup(STDIN_FILENO);
	if (saved_stdout < 0)
		return (perror("minishell: dup"), 1);
	if (saved_stdin < 0)
		return (perror("minishell: dup"), close(saved_stdout), 1);
	if (redirections(cmd->redirs, err_redir))
	{
		if (dup2(saved_stdout, STDOUT_FILENO) < 0)
			struct_err_redir_dup2(err_redir, 0, errno);
		if (dup2(saved_stdin, STDIN_FILENO) < 0)
			struct_err_redir_dup2(err_redir, 0, errno);
		print_redir_error(err_redir, cmd);
		return (close(saved_stdout), close(saved_stdin), 1);
	}
	if (dup2(saved_stdout, STDOUT_FILENO) < 0)
		return (close(saved_stdin), close(saved_stdout),
			struct_err_redir_dup2(err_redir, 0, errno),
			print_redir_error(err_redir, cmd), 1);
	if (dup2(saved_stdin, STDIN_FILENO) < 0)
		return (close(saved_stdin), close(saved_stdout),
			struct_err_redir_dup2(err_redir, 0, errno),
			print_redir_error(err_redir, cmd), 1);
	return (close(saved_stdout), close(saved_stdin), 0);
}

static int	exec_one_cmd(t_command *cmd, t_shell *shell,
	t_redir_error *err_redir, t_exec_error *err_exec)
{
	pid_t	pid;

	if (!cmd->argv || !cmd->argv[0])
	{
		if (cmd->redirs)
			return (exec_one_redirection(cmd, err_redir));
		else
			return (1);
	}
	if (is_builtin(cmd->argv[0]))
		return (exec_one_builtin_safety(cmd, shell, err_redir));
	signals_setup_mode_execution();
	pid = fork();
	if (pid < 0)
		return (perror("minishell: fork"), signals_setup_mode_prompt(), 1);
	if (pid == 0)
	{
		signals_setup_mode_child();
		process_one_child(cmd, err_redir, err_exec, shell);
		exit(1);
	}
	return (wait_one_child(pid));
}

static int	exec_multi_commands(t_command *cmd, t_shell *shell,
		t_redir_error *err_redir, t_exec_error *err_exec)
{
	t_pipeline_data	data;
	int				last_status;

	init_pipeline_data(&data, cmd, shell);
	signals_setup_mode_execution();
	last_status = loop_pipeline(cmd, &data, err_redir, err_exec);
	signals_setup_mode_prompt();
	return (last_status);
}

int	program_principal(t_command *cmd, t_shell *shell)
{
	t_redir_error	err_redir;
	t_exec_error	err_exec;

	init_err_redir(&err_redir);
	init_err_exec(&err_exec);
	if (!cmd)
		return (0);
	if (cmd->argv && cmd->argv[0]
		&& ft_strchr(cmd->argv[0], '=') && !cmd->argv[1])
	{
		shell->last_status = add_var_local(shell->env, cmd->argv[0]);
		return (shell->last_status);
	}
	if (!cmd->next)
		shell->last_status = exec_one_cmd(cmd, shell, &err_redir, &err_exec);
	else
		shell->last_status = exec_multi_commands(cmd, shell, &err_redir,
				&err_exec);
	return (shell->last_status);
}
