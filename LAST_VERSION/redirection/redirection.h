/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 00:00:00 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/28 11:27:43 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef REDIRECTION_H
# define REDIRECTION_H

# include <fcntl.h>
# include "../expansion/expansion.h"

typedef t_exp_redir	t_redir;

typedef enum e_syscall_kind
{
	SYSCALL_OPEN,
	SYSCALL_DUP2,
	SYSCALL_CLOSE,
	SYSCALL_PIPE,
	SYSCALL_EXECVE,
}	t_syscall_kind;

typedef enum e_redir_error_type
{
	REDIR_ERR_AMBIGUOUS,
	REDIR_ERR_IO,
	REDIR_ERR_NOMEM
}	t_redir_error_type;

typedef struct s_redir_error
{
	t_redir_error_type	type;
	union
	{
		int	redir_index;
		struct
		{
			int				redir_index;
			t_syscall_kind	syscall;
			int				err_no;
		}	s_io;
		int	err_no;
	};
}	t_redir_error;

/* --- REDIRECTIONS --- */

int		redirections(t_redir *redirs, t_redir_error *err_redir);
void	struct_err_redir_dup2(t_redir_error *err_redir, int index, int err);
void	init_err_redir(t_redir_error *err_redir);

#endif
