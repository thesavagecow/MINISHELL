/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlabrous <jlabrous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/14 15:39:07 by jlabrous          #+#    #+#             */
/*   Updated: 2026/04/13 16:59:57 by jlabrous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexing.h"

int	lex_word_token(const char **input, t_token **token, t_lex_error *err)
{
	t_segment	*segments;

	segments = NULL;
	while (**input && **input != ' ' && **input != '\t'
		&& **input != '|' && **input != '<' && **input != '>')
	{
		if (**input == '\'' || **input == '"')
		{
			if (scan_quoted_segment(input, &segments, err))
				return (free_segments(segments), 1);
		}
		else
		{
			if (scan_unquoted_segment(input, &segments, err))
				return (free_segments(segments), 1);
		}
	}
	if (new_word_token(segments, token, err))
		return (free_segments(segments), 1);
	return (0);
}

int	lex_operator_token(const char **input, t_token **token, t_lex_error *err)
{
	if (**input == '|')
		return ((*input)++, new_operator_token(OP_PIPE, token, err));
	if (**input == '<' && (*input)[1] == '<')
		return ((*input) += 2, new_operator_token(OP_HEREDOC, token, err));
	if (**input == '>' && (*input)[1] == '>')
		return ((*input) += 2, new_operator_token(OP_APPEND, token, err));
	if (**input == '<')
		return ((*input)++, new_operator_token(OP_IN, token, err));
	return ((*input)++, new_operator_token(OP_OUT, token, err));
}

int	lexer(const char *input, t_token **tokens, t_lex_error *err)
{
	t_token	*token;

	*tokens = NULL;
	while (*input)
	{
		while (*input == ' ' || *input == '\t')
			input++;
		if (*input == '\0')
			break ;
		token = NULL;
		if (*input == '|' || *input == '<' || *input == '>')
		{
			if (lex_operator_token(&input, &token, err))
				return (free_tokens(*tokens), *tokens = NULL, 1);
		}
		else
		{
			if (lex_word_token(&input, &token, err))
				return (free_tokens(*tokens), *tokens = NULL, 1);
		}
		append_token(tokens, token);
	}
	return (0);
}
