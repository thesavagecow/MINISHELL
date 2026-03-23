/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 18:01:44 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/19 18:01:44 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

static void	remove_node(t_env **env, char *name)
{
	t_env	*curr;
	t_env	*prev;

	curr = *env;
	prev = NULL;
	while (curr)
	{
		if (ft_strcmp(curr->name, name) == 0)
		{
			if (prev)
				prev->next = curr->next;
			else
				*env = curr->next;
			free(curr->name);
			free(curr->value);
			free(curr);
			return ;
		}
		prev = curr;
		curr = curr->next;
	}
}

static int	find_target(char *argv, t_env **env)
{
	char	*name;
	char	*equal;
	int		retour;

	retour = 0;
	equal = ft_strchr(argv, '=');
	if (equal)
	{
		name = extract_name(argv);
		if (!name)
			return (1);
	}
	else
		name = argv;
	if (!verif_name(name))
	{
		fprintf(stderr, "minishell: unset: `%s': not a valid identifier\n",
			argv);
		retour = 1;
	}
	else if (verif_name_in_env(*env, name))
		remove_node(env, name);
	if (equal)
		free(name);
	return (retour);
}

int	builtin_unset(char **argv, t_env **env)
{
	int		i;
	int		retour;

	i = 1;
	retour = 0;
	while (argv[i])
	{
		if (find_target(argv[i], env))
			retour = 1;
		i++;
	}
	return (retour);
}
