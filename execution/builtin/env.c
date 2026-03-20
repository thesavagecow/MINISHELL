/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 18:04:26 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/19 18:04:26 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

int builtin_env(char **argv, t_env *env)
{
    if (argv[1])
        return (fprintf(stderr, "minishell: env: too many arguments\n"), 1);
    while (env)
    {
        if (env->exported == true && env->name && env->value)
            printf("%s=%s\n", env->name, env->value);
        env = env->next;
    }
    return (0);
}