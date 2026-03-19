/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 18:04:04 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/19 18:04:04 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

int builtin_pwd(char **argv)
{
    char current_doss[1024];

    if (argv[1] != NULL && (argv[1][0] == '-' && ft_strcmp(argv[1], "--") != 0))
    {
        if (argv[1][1])
            return (fprintf(stderr, "minishell: pwd: %c%c: invalid option\n", argv[1][0], 
            argv[1][1]), 2);
        else 
            return (fprintf(stderr, "minishell: pwd: %c: invalid option\n", argv[1][0]), 2);
    }
    if (!getcwd(current_doss, sizeof(current_doss)))
        return (perror("minishell: pwd"), 1);
    return (printf("%s\n", current_doss), 0);
}
