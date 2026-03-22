/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_struct.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 17:07:16 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/19 17:07:16 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

void	init_err_exec(t_exec_error *err_exec)
{
	err_exec->type = EXEC_ERR_NOMEM;
	err_exec->cmd_index = 0;
	err_exec->err_no = 0;
	err_exec->s_sys.cmd_index = 0;
	err_exec->s_sys.syscall = SYSCALL_OPEN;
	err_exec->s_sys.err_no = 0;
}

void	init_err_redir(t_redir_error *err_redir)
{
	err_redir->type = REDIR_ERR_NOMEM;
	err_redir->s_io.redir_index = 0;
	err_redir->s_io.syscall = SYSCALL_OPEN;
	err_redir->s_io.err_no = 0;
	err_redir->err_no = 0;
}

void	init_pipeline_data(t_pipeline_data *data, t_command *cmd,
		t_shell *shell)
{
	data->index = 0;
	data->first_cmd = cmd;
	data->prev_fd = -1;
	data->shell = shell;
}
