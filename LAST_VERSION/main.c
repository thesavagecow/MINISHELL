/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 22:17:26 by jlabrous          #+#    #+#             */
/*   Updated: 2026/04/07 10:15:51 by lporrett         ###   ########.fr       */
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

extern char				**environ;
volatile sig_atomic_t	g_signal = 0;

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

static int	handle_line(char *line, t_shell *shell)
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
	program_principal(exp_commands, shell);
	if (shell->exit)
	{
		free_exp_commands(exp_commands);
		free_commands(commands);
		free_tokens(tokens);
		return (2);
	}
	free_exp_commands(exp_commands);
	free_commands(commands);
	free_tokens(tokens);
	return (0);
}

char **default_env(void)
{
	char	cwd[1024];
	char	**env;

	env = calloc(4, sizeof(char *));
	if (!env)
		return (NULL);
	if (!getcwd(cwd, sizeof(cwd)))
		return (free(env), NULL);
	env[0] = ft_strjoin("PWD=", cwd);
	if (!env[0])
		return (free(env), NULL);
	env[1] = ft_strdup("SHLVL=1");
	if (!env[1])
		return (free_tab(env), NULL);
	env[2] = ft_strdup("_=./minishell");
	if (!env[2])
		return (free_tab(env), NULL);
	env[3] = NULL;
	return (env);
}

void set_shlvl(t_env *env)
{
	int		level;
	char	*lvl;

	lvl = get_env_value(env, "SHLVL");
	if (!lvl)
		return ;
	level = ft_atoi(lvl) + 1;
	lvl = ft_itoa(level);
	if (!lvl)
		return ;
	replace_value_env(env, "SHLVL", lvl);
	free(lvl);
}

void replace_endl_line(char **line)
{
	size_t	len;

	if (!*line || (*line)[0] == '\0')
		return ;
	len = ft_strlen(*line) - 1;
	if ((*line)[len] == '\n')
		(*line)[len] = '\0';
	else
		return ;
}

int	main(void)
{
	t_shell	shell;
	t_env	*env;
	char	*line;
	int		ret;

	if (!environ || !environ[0])
		environ = default_env();
	env = convert_tab_to_list(environ);
	shell.env = &env;
	shell.exit = 0;
	shell.last_status = 0;
	set_shlvl(env);
	if (!isatty(STDIN_FILENO))
	{
		signal(SIGINT, SIG_DFL);
		signal(SIGQUIT, SIG_DFL);
		line = get_next_line(STDIN_FILENO);
		replace_endl_line(&line);
		while (line)
		{
			ret = handle_line(line, &shell);
			if (ret == 2)
			{
				free(line);
				free_env(env);
				return (shell.last_status);
			}
			free(line);
			line = get_next_line(STDIN_FILENO);
			replace_endl_line(&line);
		}
		return (shell.last_status);
	}
	else
	{
		while (1)
		{
			signals_setup_mode_prompt();
			line = readline("minishell$ ");
			if (g_signal == SIGINT)
			{
				shell.last_status = 130;
				g_signal = 0;
				free(line);
				continue ;
			}
			if (line == NULL)
				return (free_env(env), write(1, "exit\n", 5), shell.last_status);
			if (*line != '\0')
			{
				add_history(line);
				ret = handle_line(line, &shell);
				if (ret == 2)
				{
					free(line);
					free_env(env);
					return (shell.last_status);
				}
			}
			free(line);
		}
	}
}
