/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   convert_list_tab.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 18:08:15 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/19 18:08:15 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

char **convert_list_to_tab(t_env *env)
{
    int i;
    t_env *len;
    char **tab;
    char *tmp;

    len = env;
    i = 0;
    while(len)
    {
        if (len->exported == true && len->value)
            i++;
        len = len->next;
    }
    tab = malloc(sizeof(char *) * (i + 1));
    if (!tab)
        return (NULL);
    i = 0;
    while (env)
    {
        if (env->exported == true && env->value)
        {
            tab[i] = ft_strdup(env->name);
            if (!tab[i])
                return (free_tab(tab), NULL);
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
            i++;
        }
        env = env->next;
    }
    tab[i] = NULL;
    return (tab);
}
