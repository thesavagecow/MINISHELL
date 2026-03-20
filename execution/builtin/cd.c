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

t_env *new_env_node(char *name, char *value)
{
    t_env *new_node;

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
        {
            free(new_node->name);
            free(new_node);
            return (NULL);
        }
    }
    else 
        new_node->value = NULL;
    new_node->exported = true;
    new_node->next = NULL;
    return (new_node);
}

char *get_env_value(t_env *env, char *str)
{
    while (env)
    {
        if (ft_strcmp(env->name, str) == 0)
            return (env->value);
        env = env->next;
    }
    return (NULL);
}

int builtin_cd(char **argv, t_env **env)
{
    char cwd[1024];
	char *dossier;

    dossier = NULL;
    if (!getcwd(cwd, sizeof(cwd)))
        return (fprintf(stderr, "minishell: cd: error getting current directory\n"), 1);
    if (argv[1] && argv[2])
        return (fprintf(stderr, "minishell: cd: too many arguments\n"), 1);
    if (!argv[1])
    {
        dossier = get_env_value(*env, "HOME");
        if (!dossier)
            return (fprintf(stderr, "minishell: cd: HOME not set\n"), 1);
    }
    else if (ft_strcmp(argv[1], "-") == 0)
    {
        dossier = get_env_value(*env, "OLDPWD");
        if (!dossier)
            return (fprintf(stderr, "minishell: cd: OLDPWD not set\n"), 1);
        printf("%s\n", dossier);
    }
    else
	    dossier = argv[1];
	if (chdir(dossier) != 0)
        return (fprintf(stderr, "minishell: cd: %s: %s\n", dossier, strerror(errno)), 1);
    if (get_env_value(*env, "OLDPWD"))
        replace_value_env(*env, "OLDPWD", cwd);
    else
        add_back(env, new_env_node("OLDPWD", cwd));
    if (!getcwd(cwd, sizeof(cwd)))
        return (fprintf(stderr, "minishell: cd: error getting new directory\n"), 1);
    if (get_env_value(*env, "PWD"))
        replace_value_env(*env, "PWD", cwd);
    else
        add_back(env, new_env_node("PWD", cwd));
    return (0);
}