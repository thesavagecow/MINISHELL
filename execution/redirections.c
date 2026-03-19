/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirections.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 17:13:26 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/19 17:13:26 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

int	redirections(t_redir *redirs, t_redir_error *err_redir)
{
	int		fd;
    int     index;
	char	*file;

    index = 0;
	while (redirs)
	{
		file = redirs->u_data.target;
		if (redirs->type == OP_IN)
		{
			fd = open(file, O_RDONLY);
			if (fd < 0)
            {
                err_redir->type = REDIR_ERR_IO;
                err_redir->io.redir_index = index;
                err_redir->io.syscall = SYSCALL_OPEN;
                err_redir->io.err_no = errno;
                return (1);
            }
			if (dup2(fd, STDIN_FILENO) < 0)
            {
                close(fd);
                err_redir->type = REDIR_ERR_IO;
                err_redir->io.redir_index = index;
                err_redir->io.syscall = SYSCALL_DUP2;
                err_redir->io.err_no = errno;
                return (1);
            }
			close(fd);
		}
		else if (redirs->type == OP_OUT)
		{
			fd = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
			if (fd < 0)
            {
                err_redir->type = REDIR_ERR_IO;
                err_redir->io.redir_index = index;
                err_redir->io.syscall = SYSCALL_OPEN;
                err_redir->io.err_no = errno;
                return (1);
            }
			if (dup2(fd, STDOUT_FILENO) < 0)
            {
                close(fd);
                err_redir->type = REDIR_ERR_IO;
                err_redir->io.redir_index = index;
                err_redir->io.syscall = SYSCALL_DUP2;
                err_redir->io.err_no = errno;
                return (1);
            }
			close(fd);
		}
		else if (redirs->type == OP_APPEND)
		{
			fd = open(file, O_WRONLY | O_CREAT | O_APPEND, 0644);
			if (fd < 0)
            {
                err_redir->type = REDIR_ERR_IO;
                err_redir->io.redir_index = index;
                err_redir->io.syscall = SYSCALL_OPEN;
                err_redir->io.err_no = errno;
                return (1);
            }
			if (dup2(fd, STDOUT_FILENO) < 0)
            {
                close(fd);
                err_redir->type = REDIR_ERR_IO;
                err_redir->io.redir_index = index;
                err_redir->io.syscall = SYSCALL_DUP2;
                err_redir->io.err_no = errno;
                return (1);
            }
			close(fd);
		}
		else if (redirs->type == OP_HEREDOC)
		{
			if (dup2(redirs->u_data.fd, STDIN_FILENO) < 0)
            {
                close(redirs->u_data.fd);
                err_redir->type = REDIR_ERR_IO;
                err_redir->io.redir_index = index;
                err_redir->io.syscall = SYSCALL_DUP2;
                err_redir->io.err_no = errno;
                return (1);
            }
			close(redirs->u_data.fd);
		}
		redirs = redirs->next;
        index++;
	}
    return (0);
}
