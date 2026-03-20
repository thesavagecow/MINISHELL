/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   convert_tab_list.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 17:08:55 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/19 17:08:55 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

char *extract_name(char *arg)
{
    int i;
    char *name;

    i = 0;
    name = NULL;
    if (!ft_strchr(arg, '='))
    {
        name = ft_strdup(arg);
        if (!name)
            return (NULL);
        return (name);
    }
    while (arg[i] != '=')
        i++;
    name = malloc(sizeof(char) * (i + 1));
    if (!name)
        return (NULL);
    i = 0; 
    while (arg[i] != '=')
    {
        name[i] = arg[i];
        i++;
    }
    name[i] = '\0';
    return (name);
}

char *extract_value(char *arg)
{
    char *value;
    if (!ft_strchr(arg, '='))
        return (NULL);
    while (*arg != '=')
        arg++;
    arg++;
    value = ft_strdup(arg);
    if (!value)
        return (NULL);
    return (value);
}

t_env *new_node(char *env_line)
{
    t_env *node;
    char *equal;

    node = malloc(sizeof(t_env));
    if (!node)
        return (NULL);
    equal = ft_strchr(env_line, '=');
    node->name = extract_name(env_line);
    if (equal)
        node->value = extract_value(env_line);
    else
        node->value = NULL;
    node->exported = true;
    node->next = NULL;
    if (!node->name)
        return (free(node), NULL);
    return (node);
}

void add_back(t_env **env, t_env *new)
{
    t_env *last;

    if(!*env)
    {
        *env = new;
        return ;
    }
    last = *env;
    while (last->next)
        last = last->next;
    last->next = new;
}

t_env *convert_tab_to_list(char **envp)
{
    t_env *env;
    t_env *node;
    int i;

    i = 0;
    env = NULL;
    node = NULL;
    while (envp[i])
    {
        node = new_node(envp[i]);
        if (!node)
            return (free_env(env), NULL);
        add_back(&env, node);
        i++;
    }
    return (env);
}