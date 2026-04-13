/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlabrous <jlabrous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/14 15:38:44 by jlabrous          #+#    #+#             */
/*   Updated: 2026/04/13 17:29:14 by jlabrous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

int	parse_word(t_token **current, t_arg **args, t_parse_error *err)
{
	t_segment	*segments;
	t_arg		*arg;

	segments = (*current)->segments;
	(*current)->segments = NULL;
	if (new_arg(segments, &arg, err))
		return (free_segments(segments), 1);
	append_arg(args, arg);
	*current = (*current)->next;
	return (0);
}

int	parse_redirections(t_token **current, t_parse_redir **redirs,
		t_parse_error *err)
{
	t_segment		*segments;
	t_parse_redir	*redir;

	if ((*current)->next == NULL)
		return (err->type = PARSE_ERR_SYNTAX,
			err->unexpected = UNEXPECTED_NEWLINE, 1);
	if ((*current)->next->type != TOK_WORD)
		return (err->type = PARSE_ERR_SYNTAX,
			err->unexpected = (t_unexpected_token)(*current)->next->operator,
			1);
	segments = (*current)->next->segments;
	(*current)->next->segments = NULL;
	if (new_redir((*current)->operator, segments, &redir, err))
		return (free_segments(segments), 1);
	append_redir(redirs, redir);
	*current = (*current)->next->next;
	return (0);
}

int	parse_pipe(t_token **current, t_parse_error *err)
{
	if ((*current)->next == NULL)
		return (err->type = PARSE_ERR_SYNTAX,
			err->unexpected = UNEXPECTED_NEWLINE, 1);
	if ((*current)->next->type == TOK_OPERATOR
		&& (*current)->next->operator == OP_PIPE)
		return (err->type = PARSE_ERR_SYNTAX,
			err->unexpected = UNEXPECTED_PIPE, 1);
	*current = (*current)->next;
	return (0);
}

typedef struct s_parser_ctx
{
	t_token			*current;
	t_parse_redir	*redirs;
	t_arg			*args;
}	t_parser_ctx;

static int	parse_token(t_parser_ctx *ctx, t_parse_command **commands,
		t_parse_error *err)
{
	t_parse_command	*command;

	if (ctx->current->type == TOK_WORD)
		return (parse_word(&ctx->current, &ctx->args, err));
	if (ctx->current->operator != OP_PIPE)
		return (parse_redirections(&ctx->current, &ctx->redirs, err));
	if (ctx->args == NULL && ctx->redirs == NULL)
	{
		err->type = PARSE_ERR_SYNTAX;
		err->unexpected = UNEXPECTED_PIPE;
		return (1);
	}
	if (parse_pipe(&ctx->current, err))
		return (1);
	if (new_command(ctx->redirs, ctx->args, &command, err))
		return (1);
	append_command(commands, command);
	ctx->redirs = NULL;
	ctx->args = NULL;
	return (0);
}

int	parser(t_token *tokens, t_parse_command **commands, t_parse_error *err)
{
	t_parser_ctx		ctx;
	t_parse_command		*command;

	*commands = NULL;
	ctx.current = tokens;
	ctx.redirs = NULL;
	ctx.args = NULL;
	while (ctx.current)
	{
		if (parse_token(&ctx, commands, err))
			return (free_commands(*commands), *commands = NULL,
				free_redirs(ctx.redirs), free_args(ctx.args), 1);
	}
	if (ctx.args == NULL && ctx.redirs == NULL)
		return (0);
	if (new_command(ctx.redirs, ctx.args, &command, err))
		return (free_redirs(ctx.redirs), free_args(ctx.args), 1);
	append_command(commands, command);
	return (0);
}
