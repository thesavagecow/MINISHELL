/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   convert_list_tab.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 18:08:15 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/28 16:10:04 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"

static int	len_tab_for_env(t_env *env)
{
	t_env	*tmp;
	int		len;

	len = 0;
	tmp = env;
	while (tmp)
	{
		if (tmp->exported == true && tmp->value)
			len++;
		tmp = tmp->next;
	}
	return (len);
}

static int	len_tab_for_export(t_env *env)
{
	t_env	*tmp;
	int		len;

	len = 0;
	tmp = env;
	while (tmp)
	{
		if (tmp->exported == true)
			len++;
		tmp = tmp->next;
	}
	return (len);
}

static char	*convert_node_in_str(t_env *env)
{
	char	*tmp;
	char	*line;

	line = ft_strdup(env->name);
	if (!line)
		return (NULL);
	tmp = line;
	if (env->value)
	{
		line = ft_strjoin(tmp, "=");
		free(tmp);
		if (!line)
			return (NULL);
		tmp = line;
		line = ft_strjoin(tmp, env->value);
		free(tmp);
		if (!line)
			return (NULL);
	}
	return (line);
}

char	**convert_list_to_tab_for_env(t_env *env)
{
	char	**tab;
	int		i;

	tab = malloc(sizeof(char *) * (len_tab_for_env(env) + 1));
	if (!tab)
		return (NULL);
	i = 0;
	while (env)
	{
		if (env->exported == true && env->value)
		{
			tab[i] = convert_node_in_str(env);
			if (!tab[i])
				return (free_tab(tab), NULL);
			i++;
		}
		env = env->next;
	}
	tab[i] = NULL;
	return (tab);
}

char	**convert_list_to_tab_for_export(t_env *env)
{
	char	**tab;
	int		i;

	tab = malloc(sizeof(char *) * (len_tab_for_export(env) + 1));
	if (!tab)
		return (NULL);
	i = 0;
	while (env)
	{
		if (env->exported == true)
		{
			tab[i] = convert_node_in_str(env);
			if (!tab[i])
				return (free_tab(tab), NULL);
			i++;
		}
		env = env->next;
	}
	tab[i] = NULL;
	return (tab);
}
