/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_one_cmd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 19:59:07 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/23 19:59:57 by lporrett         ###   ########.fr       */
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
		exit(1);
	}
	ret = exec(cmd, *(shell->env), 0, err_exec);
	if (ret != 0)
	{
		print_exec_error(err_exec, cmd);
		exit (ret);
	}
	exit (ret);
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
			fprintf(stderr, "Quit (core dumped)\n");
		return (WTERMSIG(status) + 128);
	}
	return (0);
}
