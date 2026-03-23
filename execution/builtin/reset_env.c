/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reset_env.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 11:35:37 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/23 13:52:32 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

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
	t_env	*new_node;

	new_node = malloc(sizeof(t_env));
	if (!new_node)
		return (NULL);
	new_node->name = ft_strdup(name);
	if (!new_node->name)
		return (free(new_node), NULL);
	if (value)
	{
		new_node->value = ft_strdup(value);
		if (!new_node->value)
			return (free(new_node->name), free(new_node), NULL);
	}
	else
		new_node->value = NULL;
	new_node->exported = true;
	new_node->next = NULL;
	return (new_node);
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
