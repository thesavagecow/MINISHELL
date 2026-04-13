/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_one_cmd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 19:59:07 by lporrett          #+#    #+#             */
/*   Updated: 2026/04/13 17:27:34 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

void	process_one_child(t_command *cmd, t_redir_error *err_redir,
	t_exec_error *err_exec, t_shell *shell)
{
	int	ret;

	ret = 0;
	if (cmd->redirs && redirections(cmd->redirs, err_redir))
	{
		print_redir_error(err_redir, cmd);
		clean_child_with_exit(cmd, shell, 1);
	}
	ret = exec(cmd, *(shell->env), 0, err_exec);
	if (ret != 0)
	{
		print_exec_error(err_exec, cmd);
		clean_child_with_exit(cmd, shell, ret);
	}
	clean_child_with_exit(cmd, shell, ret);
}

int	wait_one_child(pid_t pid)
{
	int	status;

	while (waitpid(pid, &status, 0) == -1 && errno == EINTR)
	{
	}
	signals_setup_mode_prompt();
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
	{
		if (WTERMSIG(status) == SIGQUIT)
			ft_putendl_fd("Quit (core dumped)", 2);
		return (WTERMSIG(status) + 128);
	}
	return (0);
}

int	exec_one_redirection(t_command *cmd, t_redir_error *err_redir)
{
	int	saved_stdout;
	int	saved_stdin;
	int	ret;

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
	ret = redir_fd(saved_stdout, saved_stdin, err_redir, cmd);
	return (close(saved_stdout), close(saved_stdin), ret);
}

int	no_argv_with_redirs_one_cmd(t_command *cmd, t_redir_error *err_redir)
{
	if (cmd->redirs)
		return (exec_one_redirection(cmd, err_redir));
	return (1);
}
