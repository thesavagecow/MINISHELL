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

static void	struct_err_redir_open(t_redir_error *err_redir, int index, int err)
{
	err_redir->type = REDIR_ERR_IO;
	err_redir->s_io.redir_index = index;
	err_redir->s_io.syscall = SYSCALL_OPEN;
	err_redir->s_io.err_no = err;
}

static void	struct_err_redir_dup(t_redir_error *err_redir, int index, int err)
{
	err_redir->type = REDIR_ERR_IO;
	err_redir->s_io.redir_index = index;
	err_redir->s_io.syscall = SYSCALL_DUP2;
	err_redir->s_io.err_no = err;
}

static int	redirs_in_out(t_redir *redirs, t_redir_error *err_redir, int index)
{
	char	*file;
	int		fd;

	file = redirs->u_data.target;
	if (redirs->type == OP_IN)
	{
		fd = open(file, O_RDONLY);
		if (fd < 0)
			return (struct_err_redir_open(err_redir, index, errno), 1);
		if (dup2(fd, STDIN_FILENO) < 0)
			return (close(fd),
				struct_err_redir_dup(err_redir, index, errno), 1);
		close(fd);
	}
	else if (redirs->type == OP_OUT)
	{
		fd = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
		if (fd < 0)
			return (struct_err_redir_open(err_redir, index, errno), 1);
		if (dup2(fd, STDOUT_FILENO) < 0)
			return (close(fd),
				struct_err_redir_dup(err_redir, index, errno), 1);
		close(fd);
	}
	return (0);
}

static int	redirs_append_heredoc(t_redir *redirs, t_redir_error *err_redir,
		int index)
{
	char	*file;
	int		fd;

	file = redirs->u_data.target;
	if (redirs->type == OP_APPEND)
	{
		fd = open(file, O_WRONLY | O_CREAT | O_APPEND, 0644);
		if (fd < 0)
			return (struct_err_redir_open(err_redir, index, errno), 1);
		if (dup2(fd, STDOUT_FILENO) < 0)
			return (close(fd),
				struct_err_redir_dup(err_redir, index, errno), 1);
		close(fd);
	}
	else if (redirs->type == OP_HEREDOC)
	{
		if (dup2(redirs->u_data.fd, STDIN_FILENO) < 0)
			return (close(redirs->u_data.fd),
				struct_err_redir_dup(err_redir, index, errno), 1);
		close(redirs->u_data.fd);
	}
	return (0);
}

int	redirections(t_redir *redirs, t_redir_error *err_redir)
{
	int		index;

	index = 0;
	while (redirs)
	{
		if (redirs->type == OP_IN || redirs->type == OP_OUT)
		{
			if (redirs_in_out(redirs, err_redir, index) > 0)
				return (1);
		}
		else if (redirs->type == OP_APPEND || redirs->type == OP_HEREDOC)
		{
			if (redirs_append_heredoc(redirs, err_redir, index) > 0)
				return (1);
		}
		redirs = redirs->next;
		index++;
	}
	return (0);
}

/*
int	redirections(t_redir *redirs, t_redir_error *err_redir)
{
	int		fd;
	int		index;
	char	*file;

	index = 0;
	while (redirs)
	{
		file = redirs->u_data.target;
		if (redirs->type == OP_IN)
		{
			fd = open(file, O_RDONLY);
			if (fd < 0)
				return (struct_err_open(err_redir, index, errno), 1);
			if (dup2(fd, STDIN_FILENO) < 0)
				return (close(fd), struct_err_dup(err_redir, index, errno), 1);
			close(fd);
		}
		else if (redirs->type == OP_OUT)
		{
			fd = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
			if (fd < 0)
				return (struct_err_open(err_redir, index, errno), 1);
			if (dup2(fd, STDOUT_FILENO) < 0)
				return (close(fd), struct_err_dup(err_redir, index, errno), 1);
			close(fd);
		}
		else if (redirs->type == OP_APPEND)
		{
			fd = open(file, O_WRONLY | O_CREAT | O_APPEND, 0644);
			if (fd < 0)
				return (struct_err_open(err_redir, index, errno), 1);
			if (dup2(fd, STDOUT_FILENO) < 0)
				return (close(fd), struct_err_dup(err_redir, index, errno), 1);
			close(fd);
		}
		else if (redirs->type == OP_HEREDOC)
		{
			if (dup2(redirs->u_data.fd, STDIN_FILENO) < 0)
				return (close(redirs->u_data.fd),
					struct_err_dup(err_redir, index, errno), 1);
			close(redirs->u_data.fd);
		}
		redirs = redirs->next;
		index++;
	}
	return (0);
}
*/