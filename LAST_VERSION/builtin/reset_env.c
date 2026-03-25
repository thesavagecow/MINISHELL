/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reset_env.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 11:35:37 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/24 00:00:00 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"

void	replace_value_env(t_env *env, char *name, char *value)
{
	while (env)
	{
		if (ft_strcmp(env->name, name) == 0)
		{
			free(env->value);
			if (value)
			{
				env->value = ft_strdup(value);
				if (!env->value)
					return ;
			}
			else
				env->value = NULL;
			return ;
		}
		env = env->next;
	}
}

t_env	*new_env_node(char *name, char *value)
{
	t_env	*node;

	node = malloc(sizeof(t_env));
	if (!node)
		return (NULL);
	node->name = ft_strdup(name);
	if (!node->name)
		return (free(node), NULL);
	if (value)
	{
		node->value = ft_strdup(value);
		if (!node->value)
			return (free(node->name), free(node), NULL);
	}
	else
		node->value = NULL;
	node->exported = true;
	node->next = NULL;
	return (node);
}

int	verif_name_in_env(t_env *env, char *name)
{
	while (env)
	{
		if (ft_strcmp(env->name, name) == 0)
			return (1);
		env = env->next;
	}
	return (0);
}

char	*get_env_value(t_env *env, char *str)
{
	while (env)
	{
		if (ft_strcmp(env->name, str) == 0)
			return (env->value);
		env = env->next;
	}
	return (NULL);
}
