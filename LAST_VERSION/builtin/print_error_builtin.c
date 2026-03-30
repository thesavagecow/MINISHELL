/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_error_builtin.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 12:33:10 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/30 15:31:06 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"

void	print_error(char *cmd, char *dossier, int err, char *error)
{
	ft_putstr_fd("minishell: ", 2);
	if (cmd)
	{
		ft_putstr_fd(cmd, 2);
		ft_putstr_fd(": ", 2);
	}
	if (dossier)
	{
		ft_putstr_fd(dossier, 2);
		ft_putstr_fd(": ", 2);
	}
	if (error)
		ft_putstr_fd(error, 2);
	else
		ft_putstr_fd(strerror(err), 2);
	ft_putstr_fd("\n", 2);
}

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
