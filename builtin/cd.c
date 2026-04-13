/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 18:02:47 by lporrett          #+#    #+#             */
/*   Updated: 2026/04/13 18:44:19 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"
#include <unistd.h>

static int	reset_path_cd_in_env(char *curr_doss, t_env **env)
{
	char	cwd[1024];

	if (!curr_doss)
		return (print_error("cd", NULL, errno, NULL), 1);
	if (get_env_value(*env, "OLDPWD"))
		replace_value_env(*env, "OLDPWD", curr_doss);
	else
		add_back(env, new_env_node("OLDPWD", curr_doss));
	if (!getcwd(cwd, sizeof(cwd)))
		return (print_error("cd", NULL, errno, NULL), 1);
	if (get_env_value(*env, "PWD"))
		replace_value_env(*env, "PWD", cwd);
	else
		add_back(env, new_env_node("PWD", cwd));
	return (0);
}

static char	*target_directory(char **argv, t_env **env)
{
	char	*dossier;

	if (!argv[1] || ft_strcmp(argv[1], "~") == 0)
	{
		dossier = get_env_value(*env, "HOME");
		if (!dossier)
			return (print_error("cd", NULL, 0,
					"HOME not set"), NULL);
		return (dossier);
	}
	else if (ft_strcmp(argv[1], "-") == 0)
	{
		dossier = get_env_value(*env, "OLDPWD");
		if (!dossier)
			return (print_error("cd", NULL, 0,
					"OLDPWD not set"), NULL);
		ft_putendl_fd(dossier, 1);
		return (dossier);
	}
	dossier = argv[1];
	return (dossier);
}

int	builtin_cd(char **argv, t_env **env)
{
	char	cwd[1024];
	char	*dossier;
	char	*curr_doss;

	dossier = NULL;
	curr_doss = getcwd(cwd, sizeof(cwd));
	if (argv[1] && argv[2])
		return (print_error("cd", NULL, 0, "too many arguments"), 1);
	dossier = target_directory(argv, env);
	if (!dossier)
		return (1);
	if (chdir(dossier) != 0)
		return (print_error("cd", dossier, errno, NULL), 1);
	return (reset_path_cd_in_env(curr_doss, env));
}
