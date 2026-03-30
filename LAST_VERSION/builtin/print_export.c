/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_export.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 15:40:21 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/30 14:27:35 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtin.h"

static void	sort_tab(char **tab)
{
	int		i;
	int		j;
	char	*temp;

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
}

static void	print_tab(char **tab)
{
	int		i;
	char	*equal;

	i = 0;
	while (tab[i])
	{
		equal = ft_strchr(tab[i], '=');
		write(1, "export ", 7);
		if (equal)
		{
			write(1, tab[i], equal - tab[i]);
			write(1, "=\"", 2);
			ft_putstr_fd(equal + 1, 1);
			write(1, "\"", 1);
		}
		else
			write(1, tab[i], ft_strlen(tab[i]));
		write(1, "\n", 1);
		i++;
	}
}

int	print_export(t_env **env)
{
	char	**tab_env;

	tab_env = convert_list_to_tab_for_export(*env);
	if (!tab_env)
		return (1);
	sort_tab(tab_env);
	print_tab(tab_env);
	free_tab(tab_env);
	return (0);
}
