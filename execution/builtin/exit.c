/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 18:04:52 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/19 18:04:52 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

int is_numeric(char *str)
{
    int i;

    i = 0;
    while (str[i] == ' ' || (str[i] >= '\t' && str[i] <= '\r'))
        i++;
    if (str[i] == '+' || str[i] == '-')
        i++;
    if (str[i] == '\0')
        return (0);
    while (str[i] >= '0' && str[i] <= '9')
        i++;
    if (str[i] == '\0')
        return (1);
    return (0);
}

int ft_atoi(const char *str)
{
    int res;
    int sign;
    int i;

    res = 0;
    i = 0;
    sign = 1;
    while (str[i] == ' ' || (str[i] >= '\t' && str[i] <= '\r'))
        i++;
    if (str[i] == '-' || str[i] == '+')
    {
        if (str[i] == '-')
            sign *= -1;
        i++;
    }
    while (str[i] >= '0' && str[i] <= '9')
    {
        res = res * 10 + (str[i] - '0');
        i++;
    }
    return (res * sign);
}

int builtin_exit(char **argv, t_shell *shell)
{
    int nb;

    nb = 0;
    if (argv[0] && !argv[1])
    {
        printf("exit\n");
        exit (shell->last_status);
    }
    if (argv[1] && !is_numeric(argv[1]))
    {
        printf("exit\n");
        fprintf(stderr, "minishell: exit: %s: numeric argument required\n", argv[1]);
        exit(2);
    }
    if (argv[2])
    {
        printf("exit\n");
        fprintf(stderr, "minishell: exit: too many arguments\n");
        return (shell->last_status);
    }
    nb = ft_atoi(argv[1]);
    printf("exit\n");
    exit ((unsigned char)nb);
}