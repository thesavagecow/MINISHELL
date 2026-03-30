/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 18:04:04 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/30 15:33:27 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"

int	builtin_pwd(char **argv)
{
	char	current_doss[1024];

	if (argv[1] != NULL && (argv[1][0] == '-'
		&& ft_strcmp(argv[1], "--") != 0))
	{
		if (argv[1][1])
			return (print_invalid_option("pwd", argv[1][0], argv[1][1]), 2);
		else
			return (print_invalid_option("pwd", argv[1][0], 0), 2);
	}
	if (!getcwd(current_doss, sizeof(current_doss)))
		return (print_error("pwd", NULL, errno, NULL), 1);
	return (ft_putendl_fd(current_doss, 1), 0);
}
