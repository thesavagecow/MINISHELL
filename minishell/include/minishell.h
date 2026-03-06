/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/27 00:27:03 by jlabrous          #+#    #+#             */
/*   Updated: 2026/03/06 17:20:21 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <fcntl.h>
# include <unistd.h>
# include <errno.h>
# include <signal.h>

/* --- LEXING --- */

typedef enum e_token_type
{
	TOK_WORD,
	TOK_OPERATOR
}	t_token_type;

typedef enum e_operator_type
{
	OP_PIPE,
	OP_IN,
	OP_OUT,
	OP_HEREDOC,
	OP_APPEND
}	t_operator_type;

typedef enum e_quote_type
{
	QU_NONE,
	QU_SINGLE,
	QU_DOUBLE
}	t_quote_type;

typedef struct s_segment
{
	char				*text;
	t_quote_type		quote;
	struct s_segment	*next;
}	t_segment;

typedef struct s_token
{
	t_token_type	type;
	union
	{
		t_segment		*segments;
		t_operator_type	operator;
	}	u_data;
	struct s_token	*next;
}	t_token;

/* --- PARSING & COLLECTE HEREDOCS --- */

typedef struct s_heredoc
{
	t_segment	*delim;
	int			fd;
}	t_heredoc;

typedef struct s_redir
{
	t_operator_type	type;
	union
	{
		t_segment	*target;
		t_heredoc	heredoc;
	}	u_data;
	struct s_redir	*next;
}	t_redir;

typedef struct s_arg
{
	t_segment		*segments;
	struct s_arg	*next;
}	t_arg;

typedef struct s_command
{
	t_redir				*redirs;
	t_arg				*args;
	struct s_command	*next;
}	t_command;

/* t_cmd *pipeline */

/* --- EXPANSIONS --- */

typedef struct s_redir
{
	t_operator_type	type;
	union
	{
		char	*target;
		int		fd;
	}	u_data;
	struct s_redir	*next;
}	t_redir;

typedef struct s_command
{
	char				**argv;
	t_redir				*redirs;
	struct s_command	*next;
}	t_command;

/* t_process *pipeline */

#endif
