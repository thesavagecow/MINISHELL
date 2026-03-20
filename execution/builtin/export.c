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

// converti la list envp en tab mais avec les var sans valeur qui sont exportées
char **convert_list_export(t_env *env)
{
    int i;
    t_env *len;
    char **tab;
    char *tmp;

    len = env;
    i = 0;
    tmp = NULL;
    while(len)
    {
        if (len->exported == true)
            i++;
        len = len->next;
    }
    tab = malloc(sizeof(char *) * (i + 1));
    if (!tab)
        return (NULL);
    i = 0;
    while (env)
    {
        if (env->exported == true)
        {
            tab[i] = ft_strdup(env->name);
            if (!tab[i])
                return (free_tab(tab), NULL);
            if (env->value)
            {
                tmp = tab[i];
                tab[i] = ft_strjoin(tmp, "=");
                free(tmp);
                if (!tab[i])
                    return (free_tab(tab), NULL);
                tmp = tab[i];
                tab[i] = ft_strjoin(tmp, env->value);
                free(tmp);
                if (!tab[i])
                    return (free_tab(tab), NULL);
            }
            i++;
        }
        env = env->next;
    }
    tab[i] = NULL;
    return (tab);
}

// pour 'export' = trie du tableau et print de chaque ligne du tableau
char **sort_tab(char **tab)
{
    int i;
    int j;
    char *temp;

    i = 0;
    while (tab[i])
    {
        j = i + 1;
        while (tab[j])
        {
            if (ft_strcmp(tab[i], tab[j]) > 0)
            {
                temp = tab[i];
                tab[i] = tab[j];
                tab[j] = temp;
            }
            j++;
        }
        i++;
    }
    return (tab);
}

void print_export(char **tab)
{
    int i;
    int j;

    i = 0;
    while (tab[i])
    {
        printf("export ");
        j = 0;
        while (tab[i][j] && tab[i][j] != '=')
        {
            printf("%c", tab[i][j]);
            j++;
        }
        if (tab[i][j] == '=')
        {
            printf("=\"");
            j++;
            while (tab[i][j])
            {
                printf("%c", tab[i][j]);
                j++;
            }
            printf("\"");
        }
        printf("\n");
        i++;
    }
}

void set_exported(t_env *env, char *name)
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

// modification de la liste 'env' (ajout d'une variable)
void add_line(t_env *env, char *name, char *value, char *equal)
{
    t_env *new; 
    t_env *tmp;

    new = malloc(sizeof(t_env));
    if (!new)
        return ;
    new->name = ft_strdup(name);
    if (!new->name)
        return (free(new));
    if (value)
    {
        new->value = ft_strdup(value);
        if (!new->value)
            return (free(new->name), free(new));
    }
    else
    {
        if (equal)
        {
            new->value = ft_strdup("");
            if(!new->value)
            {
                free(new->name);
                free(new);
                return ;
            }
        }
        else 
            new->value = NULL;
    }
    new->exported = true;
    new->next = NULL;
    if (!env)
        return (free(new->name), free(new->value), free(new)) ;
    tmp = env;
    while (tmp->next)
        tmp = tmp->next;
    tmp->next = new;
}

void replace_value_env(t_env *env, char *name, char *value)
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

int add_export(char **argv, t_env *env)
{
    char *name; 
    char *value; 
    char *equal;
    int i; 
    int retour;

    name = NULL;
    value = NULL;
    i = 1;
    retour = 0;
    while (argv[i])
    {
        equal = ft_strchr(argv[i], '=');
        if (!equal) // CAS 1 (ex: export HELLO)
        {
            name = argv[i];
            if (!verif_name(name))
            {
                fprintf(stderr, "minishell: export: `%s': not a valid identifier\n", name);
                retour = 1;
                i++;
                continue ;
            }
            if (!verif_name_in_env(env, name))
                add_line(env, name, NULL, equal);
            else 
                set_exported(env, name);
        }
        else // CAS 2 ET 3
        {
            name = extract_name(argv[i]);
            if (!name)
                return (1);
            if (!verif_name(name))
            {
                fprintf(stderr, "minishell: export: `%s': not a valid identifier\n", argv[i]);
                free(name);
                retour = 1;
                i++;
                continue ;
            }
            value = extract_value(argv[i]);
            if (!value)
                return (free(name), 1);
            if (value[0] == '\0') 
            {
                if (!verif_name_in_env(env, name))
                    add_line(env, name, "", equal);
                else
                {
                    replace_value_env(env, name, "");
                    set_exported(env, name);
                }
            }
            else 
            {
                if (!verif_name_in_env(env, name))
                    add_line(env, name, value, equal);
                else
                {
                    replace_value_env(env, name, value);
                    set_exported(env, name);
                }
            }
            free(name); 
            free(value);
        }
        i++;
    }
    return (retour);
}

int builtin_export(char **argv, t_env **env)
{
    char **tab_env;
    int retour;

    tab_env = NULL;
    if (!argv[1] || ft_strcmp(argv[1], "--") == 0)
    {
        tab_env = convert_list_export(*env);
        if (!tab_env)
            return (1);
        return (sort_tab(tab_env), print_export(tab_env), free_tab(tab_env), 0);
    }
    retour = add_export(argv, *env);
    return (retour);
}