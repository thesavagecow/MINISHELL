/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_error.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 17:07:51 by lporrett          #+#    #+#             */
/*   Updated: 2026/04/08 20:14:35 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

t_redir	*get_redir_index(t_command *cmd, int index)
{
	t_redir	*redir;
	int		i;

	i = 0;
	redir = cmd->redirs;
	while (redir)
	{
		if (i == index)
			return (redir);
		redir = redir->next;
		i++;
	}
	return (NULL);
}

void	print_redir_error(t_redir_error *err, t_command *cmd)
{
	t_redir	*redir;
	int		index;

	index = err->s_io.redir_index;
	redir = get_redir_index(cmd, index);
	if (!redir)
		return ;
	if (redir->type != OP_HEREDOC)
		print_error(redir->target, NULL, err->s_io.err_no, NULL);
}

t_command	*get_exec_index(t_command *cmd, int index)
{
	int	i;

	i = 0;
	while (cmd)
	{
		if (i == index)
			return (cmd);
		cmd = cmd->next;
		i++;
	}
	return (NULL);
}

void	print_exec_error(t_exec_error *err, t_command *cmd)
{
	t_command	*err_cmd;
	int			index;

	if (err->type == EXEC_ERR_SYS)
		index = err->s_sys.cmd_index;
	else
		index = err->cmd_index;
	err_cmd = get_exec_index(cmd, index);
	if (!err_cmd || !err_cmd->argv || !err_cmd->argv[0])
		return ;
	if (err->type == EXEC_ERR_CMD_NOT_FOUND)
		print_error(err_cmd->argv[0], NULL, 0, "command not found");
	else if (err->type == EXEC_ERR_NO_SUCH_FILE)
		print_error(err_cmd->argv[0], NULL, 0, "No such file or directory");
	else if (err->type == EXEC_ERR_PERMISSION)
		print_error(err_cmd->argv[0], NULL, 0, "Permission denied");
	else if (err->type == EXEC_ERR_IS_DIR)
		print_error(err_cmd->argv[0], NULL, 0, "Is a directory");
	else if (err->type == EXEC_ERR_SYS)
		print_error(err_cmd->argv[0], NULL, err->s_sys.err_no, NULL);
	else if (err->type == EXEC_ERR_NOMEM)
		print_error(NULL, NULL, 0, "memory allocation error");
}
