/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/13 17:44:18 by lporrett          #+#    #+#             */
/*   Updated: 2026/04/13 17:48:59 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <readline/history.h>
#include "lexing/lexing.h"
#include "parsing/parsing.h"
#include "heredoc/heredoc.h"
#include "expansion/expansion.h"
#include "execution/execution.h"
#include "builtin/builtin.h"

static int	handle_lex(char *line, t_token **tokens, t_shell *shell)
{
	t_lex_error	err;

	if (lexer(line, tokens, &err))
	{
		if (err.type == LEX_ERR_UNCLOSED_QUOTE)
			print_lex_error(err.quote);
		else
			perror("minishell");
		shell->last_status = 2;
		return (1);
	}
	return (0);
}

static int	handle_parse(t_token *tokens, t_parse_command **commands,
		t_shell *shell)
{
	t_parse_error	err;

	if (parser(tokens, commands, &err))
	{
		if (err.type == PARSE_ERR_SYNTAX)
			print_parse_error(err.unexpected);
		else
			perror("minishell");
		shell->last_status = 2;
		return (1);
	}
	return (0);
}

static int	handle_collect(t_parse_command *commands, t_shell *shell)
{
	t_heredoc_error	err;

	if (collect_heredocs(commands, shell, &err))
	{
		perror("minishell");
		free_commands(commands);
		shell->last_status = 1;
		return (1);
	}
	if (g_signal == SIGINT)
	{
		shell->last_status = 130;
		g_signal = 0;
		free_commands(commands);
		return (1);
	}
	return (0);
}

static int	handle_expand(t_parse_command *commands, t_exp_command **exp,
		t_shell *shell)
{
	t_expand_error	err;

	if (expand(commands, exp, shell, &err))
	{
		print_expand_error(&err);
		if (err.type == EXPAND_ERR_AMBIGUOUS_REDIR)
			free(err.word);
		shell->last_status = 1;
		return (1);
	}
	return (0);
}

int	handle_line(char *line, t_shell *shell)
{
	t_token			*tokens;
	t_parse_command	*commands;
	t_exp_command	*exp_commands;

	tokens = NULL;
	commands = NULL;
	exp_commands = NULL;
	if (handle_lex(line, &tokens, shell))
		return (1);
	if (handle_parse(tokens, &commands, shell))
		return (free_tokens(tokens), 1);
	if (handle_collect(commands, shell))
		return (free_tokens(tokens), 1);
	if (handle_expand(commands, &exp_commands, shell))
		return (free_tokens(tokens), free_commands(commands), 1);
	free_commands(commands);
	free_tokens(tokens);
	program_principal(exp_commands, shell);
	if (shell->exit)
		return (free_exp_commands(exp_commands), 2);
	free_exp_commands(exp_commands);
	return (0);
}
