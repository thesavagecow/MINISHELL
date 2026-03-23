/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_export.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 15:40:21 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/23 15:50:52 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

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
	int	i;
	int	j;

	i = 0;
	while (tab[i])
	{
		printf("export ");
		j = 0;
		while (tab[i][j] && tab[i][j] != '=')
			printf("%c", tab[i][j++]);
		if (tab[i][j] == '=')
		{
			printf("=\"");
			j++;
			while (tab[i][j])
				printf("%c", tab[i][j++]);
			printf("\"");
		}
		printf("\n");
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
