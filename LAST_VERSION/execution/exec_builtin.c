/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_builtin.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 18:05:28 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/31 12:56:07 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"
#include "../builtin/builtin.h"

int	is_builtin(char *cmd)
{
	if (!cmd)
		return (0);
	if (ft_strcmp(cmd, "echo") == 0)
		return (1);
	if (ft_strcmp(cmd, "cd") == 0)
		return (1);
	if (ft_strcmp(cmd, "pwd") == 0)
		return (1);
	if (ft_strcmp(cmd, "export") == 0)
		return (1);
	if (ft_strcmp(cmd, "unset") == 0)
		return (1);
	if (ft_strcmp(cmd, "env") == 0)
		return (1);
	if (ft_strcmp(cmd, "exit") == 0)
		return (1);
	return (0);
}

int	execute_builtin(t_command *cmd, t_shell *shell)
{
	if (ft_strcmp(cmd->argv[0], "echo") == 0)
		return (builtin_echo(cmd->argv));
	if (ft_strcmp(cmd->argv[0], "cd") == 0)
		return (builtin_cd(cmd->argv, shell->env));
	if (ft_strcmp(cmd->argv[0], "pwd") == 0)
		return (builtin_pwd(cmd->argv));
	if (ft_strcmp(cmd->argv[0], "export") == 0)
		return (builtin_export(cmd->argv, shell->env));
	if (ft_strcmp(cmd->argv[0], "unset") == 0)
		return (builtin_unset(cmd->argv, shell->env));
	if (ft_strcmp(cmd->argv[0], "env") == 0)
		return (builtin_env(cmd->argv, *(shell->env)));
	if (ft_strcmp(cmd->argv[0], "exit") == 0)
		return (builtin_exit(cmd->argv, shell));
	return (1);
}

static void	fail_redirection(int saved_stdout, int saved_stdin,
		t_redir_error *err_redir, t_command *cmd)
{
	if (dup2(saved_stdout, STDOUT_FILENO) < 0)
		struct_err_redir_dup2(err_redir, 0, errno);
	if (dup2(saved_stdin, STDIN_FILENO) < 0)
		struct_err_redir_dup2(err_redir, 0, errno);
	print_redir_error(err_redir, cmd);
}

int	redir_fd(int saved_stdout, int saved_stdin,
		t_redir_error *err_redir, t_command *cmd)
{
	int	err_dup2;

	err_dup2 = 0;
	if (dup2(saved_stdout, STDOUT_FILENO) < 0)
	{
		struct_err_redir_dup2(err_redir, 0, errno);
		err_dup2 = 1;
	}
	if (dup2(saved_stdin, STDIN_FILENO) < 0)
	{
		struct_err_redir_dup2(err_redir, 0, errno);
		err_dup2 = 1;
	}
	if (err_dup2)
		print_redir_error(err_redir, cmd);
	return (err_dup2);
}

int	exec_one_builtin_safety(t_command *cmd, t_shell *shell,
	t_redir_error *err_redir)
{
	int	saved_stdout;
	int	saved_stdin;
	int	ret;

	if (cmd->redirs)
	{
		saved_stdout = dup(STDOUT_FILENO);
		saved_stdin = dup(STDIN_FILENO);
		if (saved_stdout < 0)
			return (perror("minishell: dup"), 1);
		if (saved_stdin < 0)
			return (perror("minishell: dup"), close(saved_stdout), 1);
		if (redirections(cmd->redirs, err_redir))
		{
			fail_redirection(saved_stdout, saved_stdin, err_redir, cmd);
			return (close(saved_stdout), close(saved_stdin), 1);
		}
		ret = execute_builtin(cmd, shell);
		redir_fd(saved_stdout, saved_stdin, err_redir, cmd);
		return (close(saved_stdout), close(saved_stdin), ret);
	}
	else
		return (execute_builtin(cmd, shell));
}
