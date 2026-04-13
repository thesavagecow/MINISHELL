/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_error_builtin.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 12:33:10 by lporrett          #+#    #+#             */
/*   Updated: 2026/04/08 20:00:38 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"

void	print_invalid_option(char *cmd, char one, char two)
{
	ft_putstr_fd("minishell: ", 2);
	ft_putstr_fd(cmd, 2);
	ft_putstr_fd(": ", 2);
	write(2, &one, 1);
	if (two)
		write(2, &two, 1);
	ft_putendl_fd(": invalid option", 2);
}

void	print_invalid_identifier(char *cmd, char *var)
{
	ft_putstr_fd("minishell: ", 2);
	ft_putstr_fd(cmd, 2);
	ft_putstr_fd(": ", 2);
	write(2, "`", 1);
	ft_putstr_fd(var, 2);
	ft_putendl_fd("': not a valid identifier", 2);
}

void	print_error_pwd(void)
{
	ft_putstr_fd("pwd: error retrieving current directory: ", 2);
	ft_putstr_fd("getcwd: cannot access parent directories: ", 2);
	ft_putendl_fd("No such file or directory", 2);
}
