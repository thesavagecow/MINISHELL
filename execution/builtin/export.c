/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 17:16:08 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/19 17:16:08 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

static int	add_var_no_equal(t_env **env, char *argv, char *equal)
{
	char	*name;

	name = argv;
	if (!verif_name(name))
	{
		fprintf(stderr, "minishell: export: `%s': not a valid identifier\n",
			name);
		return (1);
	}
	if (!verif_name_in_env(*env, name))
		add_line(env, name, NULL, equal);
	else
		set_exported(*env, name);
	return (0);
}

static void	set_var_with_value(t_env **env, char *name, char *value,
	char *equal)
{
	if (!verif_name_in_env(*env, name))
		add_line(env, name, value, equal);
	else
	{
		replace_value_env(*env, name, value);
		set_exported(*env, name);
	}
}

static void	set_var_with_no_value(t_env **env, char *name, char *equal)
{
	if (!verif_name_in_env(*env, name))
		add_line(env, name, "", equal);
	else
	{
		replace_value_env(*env, name, "");
		set_exported(*env, name);
	}
}

static int	add_var_with_equal(t_env **env, char *argv, char *equal)
{
	char	*name;
	char	*value;

	name = extract_name(argv);
	if (!name)
		return (1);
	if (!verif_name(name))
	{
		fprintf(stderr, "minishell: export: `%s': not a valid identifier\n",
			argv);
		free(name);
		return (1);
	}
	value = extract_value(argv);
	if (!value)
		return (free(name), 1);
	if (value[0] == '\0')
		set_var_with_no_value(env, name, equal);
	else
		set_var_with_value(env, name, value, equal);
	return (free(name), free(value), 0);
}

int	builtin_export(char **argv, t_env **env)
{
	int		retour;
	char	*equal;
	int		i;

	equal = NULL;
	retour = 0;
	if (!argv[1] || ft_strcmp(argv[1], "--") == 0)
		return (print_export(env));
	i = 1;
	while (argv[i])
	{
		equal = ft_strchr(argv[i], '=');
		if (!equal)
		{
			if (add_var_no_equal(env, argv[i], equal))
				retour = 1;
		}
		else
		{
			if (add_var_with_equal(env, argv[i], equal))
				retour = 1;
		}
		i++;
	}
	return (retour);
}
