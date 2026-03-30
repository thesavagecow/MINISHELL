/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_pipeline_err.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/22 22:21:27 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/30 15:38:15 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

void	struct_err_exec_dup2(t_exec_error *err_exec, int index, int err)
{
	err_exec->type = EXEC_ERR_SYS;
	err_exec->s_sys.cmd_index = index;
	err_exec->s_sys.syscall = SYSCALL_DUP2;
	err_exec->s_sys.err_no = err;
}

void	err_dup2(t_exec_error *err_exec, t_pipeline_data *data, int err)
{
	struct_err_exec_dup2(err_exec, data->index, err);
	print_exec_error(err_exec, data->first_cmd);
	exit(errno_to_bash_code(err));
}

void	fork_err(t_command *cmd, t_pipeline_data *data)
{
	if (cmd->next)
	{
		close(data->pipefd[0]);
		close(data->pipefd[1]);
	}
	if (data->prev_fd != -1)
		close(data->prev_fd);
	perror("minishell: fork");
}
