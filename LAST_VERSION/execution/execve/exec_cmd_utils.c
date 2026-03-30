/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/22 19:27:12 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/30 15:53:26 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../execution.h"

int	errno_to_bash_code(int err)
{
	if (err == ENOENT || err == ENOTDIR)
		return (127);
	if (err == EACCES || err == EISDIR || err == ENOEXEC)
		return (126);
	return (1);
}

void	struct_err_execve(t_exec *struct_exec, int err)
{
	struct_exec->err->type = EXEC_ERR_SYS;
	struct_exec->err->s_sys.cmd_index = struct_exec->cmd_index;
	struct_exec->err->s_sys.syscall = SYSCALL_EXECVE;
	struct_exec->err->s_sys.err_no = err;
}
