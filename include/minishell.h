/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlabrous <jlabrous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/24 16:14:11 by jlabrous          #+#    #+#             */
/*   Updated: 2026/02/25 20:01:38 by jlabrous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

/* --- LEXING --- */

typedef enum e_token_type
{
	T_WORD,
	T_OPERATOR
}	t_token_type;

typedef enum e_operator_type
{
	O_PIPE,
	O_IN,
	O_OUT,
	O_HEREDOC,
	O_APPEND
}	t_operator_type;

typedef enum e_quote_type
{
	Q_NONE,
	Q_SINGLE,
	Q_DOUBLE
}	t_quote_type;

typedef struct s_segment
{
	char				*value;
	t_quote_type		quote;
	struct s_segment	*next;
}	t_segment;

typedef struct s_token
{
	t_token_type	type;
	union
	{
		t_segment		*word;
		t_operator_type	operator;
	}	u_data;
	struct s_token	*next;
}	t_token;

/* --- PARSING --- */

typedef enum e_redir_type
{
	R_IN,
	R_OUT,
	R_HEREDOC,
	R_APPEND
}	t_redir_type;

typedef struct s_redir
{
	t_redir_type	type;
	t_segment		*target;
	struct s_redir	*next;
}	t_redir;

typedef struct s_arg
{
	t_segment		*segments;
	struct s_arg	*next;
}	t_arg;

typedef struct s_cmd
{
	t_redir			*redirs;
	t_arg			*args;
	struct s_cmd	*next;
}	t_cmd;

t_cmd	*pipeline;

/* --- COLLECTE DES HEREDOCS --- */

#endif
