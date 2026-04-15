/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 22:17:26 by jlabrous          #+#    #+#             */
/*   Updated: 2026/04/15 17:40:16 by jlabrous         ###   ########.fr       */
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

static int	mode_no_interactif(t_shell *shell, t_env *env)
{
	char	*line;
	int		ret;

	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	line = get_next_line(STDIN_FILENO);
	shell->current_line = line;
	replace_endl_line(&line);
	while (line)
	{
		ret = handle_line(line, shell);
		if (ret == 2)
		{
			free(line);
			get_next_line(-1);
			free_env(env);
			return (shell->last_status);
		}
		free(line);
		line = get_next_line(STDIN_FILENO);
		shell->current_line = line;
		replace_endl_line(&line);
	}
	get_next_line(-1);
	return (free_env(env), shell->last_status);
}

static int	mode_interactif(t_shell *shell, t_env *env)
{
	char	*line;
	int		ret;

	rl_outstream = stderr;
	while (1)
	{
		g_signal = 0;
		signals_setup_mode_prompt();
		line = readline("minishell$ ");
		if (line == NULL)
			return (free_env(env), write(2, "exit\n", 5), shell->last_status);
		if (g_signal == SIGINT)
		{
			shell->last_status = 130;
			g_signal = 0;
		}
		else if (*line != '\0')
		{
			add_history(line);
			ret = handle_line(line, shell);
			if (ret == 2)
				return (free(line), free_env(env), shell->last_status);
		}
		free(line);
	}
}

int	main(void)
{
	t_shell	shell;
	t_env	*env;

	if (!environ || !environ[0])
		environ = default_env();
	env = convert_tab_to_list(environ);
	shell.env = &env;
	shell.exit = 0;
	shell.last_status = 0;
	shell.current_line = NULL;
	set_shlvl(env);
	if (!isatty(STDIN_FILENO))
		return (mode_no_interactif(&shell, env));
	else
		return (mode_interactif(&shell, env));
}
