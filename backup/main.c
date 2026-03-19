/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 18:07:36 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/19 18:07:36 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"


static int	handle_line(char *line, t_shell *shell)
{
	t_token		*tokens;
	t_command	*commands;

	tokens = NULL;
	commands = NULL;
	if (handle_lex(line, &tokens, shell))
		return (1);
	if (handle_parse(tokens, &commands, shell))
		return (1);
	if (handle_collect(tokens, commands, shell))
		return (1);
	/* expansions + execution */
	free_commands(commands);
	free_tokens(tokens);
	return (0);
}

int	main(int ac, char **av, char **envp)
{
	t_shell	shell;
	t_env *env;
	char	*line;

	(void)ac;
	(void)av;
	// if (!envp) = fonction default_envp
	env = convert_tab_to_list(envp);
	if (!env)
		return (1);
	shell.env = &env;
	shell.last_status = 0;
	while (1)
	{
		line = readline("minishell$ ");
		if (line == NULL)
			return (write(1, "exit\n", 5), shell.last_status);
		if (*line != '\0')
		{
			add_history(line);
			handle_line(line, &shell);
		}
		free(line);
	}
	free_env(env);
}
/* cc src/read.c -lreadline -o minishell */