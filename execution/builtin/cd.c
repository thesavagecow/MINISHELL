/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 18:02:47 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/19 18:02:47 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

static int	reset_path_cd_in_env(char *curr_doss, t_env **env)
{
	char	cwd[1024];

	if (get_env_value(*env, "OLDPWD"))
		replace_value_env(*env, "OLDPWD", curr_doss);
	else
		add_back(env, new_env_node("OLDPWD", curr_doss));
	if (!getcwd(cwd, sizeof(cwd)))
	{
		fprintf(stderr, "minishell: cd: error getting new directory\n");
		return (1);
	}
	if (get_env_value(*env, "PWD"))
		replace_value_env(*env, "PWD", cwd);
	else
		add_back(env, new_env_node("PWD", cwd));
	return (0);
}

static char	*target_directory(char **argv, t_env **env)
{
	char	*dossier;

	if (!argv[1])
	{
		dossier = get_env_value(*env, "HOME");
		if (!dossier)
			return (fprintf(stderr, "minishell: cd: HOME not set\n"), NULL);
		return (dossier);
	}
	else if (ft_strcmp(argv[1], "-") == 0)
	{
		dossier = get_env_value(*env, "OLDPWD");
		if (!dossier)
			return (fprintf(stderr, "minishell: cd: OLDPWD not set\n"), NULL);
		printf("%s\n", dossier);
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
	if (!curr_doss)
	{
		fprintf(stderr, "minishell: cd: error getting current directory\n");
		return (1);
	}
	if (argv[1] && argv[2])
		return (fprintf(stderr, "minishell: cd: too many arguments\n"), 1);
	dossier = target_directory(argv, env);
	if (!dossier)
		return (1);
	if (chdir(dossier) != 0)
	{
		fprintf(stderr, "minishell: cd: %s: %s\n", dossier, strerror(errno));
		return (1);
	}
	return (reset_path_cd_in_env(curr_doss, env));
}
