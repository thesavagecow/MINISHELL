/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/13 17:42:27 by lporrett          #+#    #+#             */
/*   Updated: 2026/04/15 17:04:15 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <readline/history.h>
#include "lexing/lexing.h"
#include "parsing/parsing.h"
#include "heredoc/heredoc.h"
#include "expansion/expansion.h"
#include "builtin/builtin.h"

char	**default_env(void)
{
	char	cwd[1024];
	char	**env;

	env = ft_calloc(5, sizeof(char *));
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
	env[3] = ft_strdup
		("PATH=/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin");
	if (!env[3])
		return (free_tab(env), NULL);
	env[4] = NULL;
	return (env);
}

void	set_shlvl(t_env *env)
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

void	replace_endl_line(char **line)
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
