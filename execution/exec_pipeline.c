/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipeline.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/22 22:10:28 by lporrett          #+#    #+#             */
/*   Updated: 2026/04/15 15:34:10 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"
#include "../builtin/builtin.h"

static int	wait_all_children_return_last(pid_t last_pid)
{
	int	status;
	int	last_exit;

	last_exit = 0;
	while (waitpid(last_pid, &status, 0) == -1 && errno == EINTR)
	{
	}
	if (WIFEXITED(status))
		last_exit = WEXITSTATUS(status);
	if (WIFSIGNALED(status))
	{
		if (WTERMSIG(status) == SIGQUIT)
			ft_putendl_fd("Quit (core dumped)", 2);
		last_exit = WTERMSIG(status) + 128;
	}
	while (wait(NULL) > 0 || errno == EINTR)
	{
	}
	return (last_exit);
}

static void	setup_pipes(t_exec_error *err_exec, t_command *cmd,
		t_pipeline_data *data)
{
	if (data->prev_fd != -1)
	{
		if (dup2(data->prev_fd, STDIN_FILENO) < 0)
			err_dup2(err_exec, data, errno);
	}
	if (cmd->next)
	{
		if (dup2(data->pipefd[1], STDOUT_FILENO) < 0)
			err_dup2(err_exec, data, errno);
		close(data->pipefd[0]);
		close(data->pipefd[1]);
	}
	if (data->prev_fd != -1)
		close(data->prev_fd);
}

static void	process_multi_children(t_exec_error *err_exec,
	t_redir_error *err_redir, t_command *cmd, t_pipeline_data *data)
{
	setup_pipes(err_exec, cmd, data);
	if (!cmd->argv || !cmd->argv[0])
	{
		no_argv_with_redirs_pipeline(cmd, err_redir, data);
		return ;
	}
	if (cmd->redirs && redirections(cmd->redirs, err_redir))
	{
		print_redir_error(err_redir, cmd);
		clean_child_with_exit(data->first_cmd, data->shell, 1);
		return ;
	}
	if (is_builtin(cmd->argv[0]))
	{
		data->ret = execute_builtin(cmd, data->shell);
		clean_child_with_exit(data->first_cmd, data->shell, data->ret);
	}
	data->ret = exec(cmd, *(data->shell->env), data->index, err_exec);
	if (data->ret != 0)
		print_exec_error(err_exec, data->first_cmd);
	clean_child_with_exit(data->first_cmd, data->shell, data->ret);
}

static void	update_pipes(t_command *cmd, t_pipeline_data *data)
{
	if (data->prev_fd != -1)
		close(data->prev_fd);
	if (cmd->next)
	{
		data->prev_fd = data->pipefd[0];
		close(data->pipefd[1]);
	}
}

int	loop_pipeline(t_command *cmd, t_pipeline_data *data,
	t_redir_error *err_redir, t_exec_error *err_exec)
{
	pid_t	pid;
	pid_t	last_pid;

	last_pid = -1;
	while (cmd)
	{
		if (cmd->next && pipe(data->pipefd) < 0)
			return (perror("minishell: pipe"), signals_setup_mode_prompt(), 1);
		pid = fork();
		if (pid < 0)
			return (fork_err(cmd, data), signals_setup_mode_prompt(), 1);
		if (cmd->next == NULL)
			last_pid = pid;
		if (pid == 0)
		{
			signals_setup_mode_child();
			process_multi_children(err_exec, err_redir, cmd, data);
			exit(1);
		}
		update_pipes(cmd, data);
		cmd = cmd->next;
		data->index++;
	}
	return (wait_all_children_return_last(last_pid));
}
