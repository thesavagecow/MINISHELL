/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 18:29:55 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/23 18:38:09 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

void	set_exported(t_env *env, char *name)
{
	while (env)
	{
		if (ft_strcmp(env->name, name) == 0)
		{
			env->exported = true;
			return ;
		}
		env = env->next;
	}
}

char	*set_value(char *value, char *equal)
{
	char	*new_value;

	if (value)
	{
		new_value = ft_strdup(value);
		if (!new_value)
			return (NULL);
	}
	else
	{
		if (equal)
		{
			new_value = ft_strdup("");
			if (!new_value)
				return (NULL);
		}
		else
			new_value = NULL;
	}
	return (new_value);
}

void	add_line(t_env **env, char *name, char *value, char *equal)
{
	t_env	*new;

	new = malloc(sizeof(t_env));
	if (!new)
		return ;
	new->name = ft_strdup(name);
	if (!new->name)
		return (free(new));
	new->value = set_value(value, equal);
	if (!new->value && equal)
		return (free(new->name), free(new));
	new->exported = true;
	new->next = NULL;
	if (!env)
		return (free(new->name), free(new->value), free(new));
	add_back(env, new);
}
