/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 18:04:52 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/25 15:18:48 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"

static int	verif_arg(char *str)
{
	int     i;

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

static int	convert_nb(const char *str, int *nb)
{
	long	res;
	int		sign;
	int		i;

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
		if (res > (LONG_MAX - (str[i] - '0')) / 10)
			return (0);
		res = res * 10 + (str[i] - '0');
		i++;
	}
	if (str[i] != '\0')
		return (0);
	res *= sign;
	*nb = (unsigned char)res;
	return (1);
}

int	builtin_exit(char **argv, t_shell *shell)
{
	int	nb;

	nb = 0;
	if (argv[0] && !argv[1])
	{
		printf("exit\n");
		shell->exit = 1;
		return (shell->last_status);
	}
	if (argv[1] && (!verif_arg(argv[1]) || !convert_nb(argv[1], &nb)))
	{
		printf("exit\n");
		fprintf(stderr, "minishell: exit: %s: numeric argument required\n",
			argv[1]);
		shell->exit = 1;
		return (2);
	}
	if (argv[2])
	{
		printf("exit\n");
		fprintf(stderr, "minishell: exit: too many arguments\n");
		shell->exit = 0;
		return (shell->last_status);
	}
	printf("exit\n");
	shell->exit = 1;
	return (nb);
}

/*
static int	parse_exit_code(const char *str, int *nb)
{
	long	res;
	int		sign;
	int		i;
	int		digit;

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
	if (str[i] < '0' || str[i] > '9')
		return (0);
	while (str[i] >= '0' && str[i] <= '9')
	{
		digit = str[i] - '0';
		if (res > (LONG_MAX - digit) / 10)
			return (0);
		res = res * 10 + digit;
		i++;
	}
	if (str[i] != '\0')
		return (0);
	res *= sign;
	*nb = (unsigned char)res;
	return (1);
}

int	builtin_exit(char **argv, t_shell *shell)
{
	int	nb;

	nb = 0;
	if (argv[0] && !argv[1])
	{
		printf("exit\n");
		shell->exit = 1;
		shell->exit_code = shell->last_status;
		return (0);
	}
	if (argv[1] && !parse_exit_code(argv[1], &nb))
	{
		printf("exit\n");
		fprintf(stderr, "minishell: exit: %s: numeric argument required\n",
			argv[1]);
		shell->exit = 1;
		shell->exit_code = 2;
		return (0);
	}
	if (argv[2])
	{
		printf("exit\n");
		fprintf(stderr, "minishell: exit: too many arguments\n");
		shell->exit = 0;
		return (1);
	}
	printf("exit\n");
	shell->exit = 1;
	shell->exit_code = nb;
	return (0);
}
 */