/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_path.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 17:11:18 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/19 17:11:18 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

char	**get_paths(char *const envp[])
{
	int		i;
	char	*value;

	i = 0;
	while (envp && envp[i])
	{
		if (envp[i][0] == 'P' && envp[i][1] == 'A'
			&& envp[i][2] == 'T' && envp[i][3] == 'H'
			&& envp[i][4] == '=')
		{
			value = envp[i] + 5;
			if (*value == '\0')
				return (NULL);
			return (split_path(value));
		}
		i++;
	}
	return (NULL);
}

char	*join_path(const char *dir, const char *cmd)
{
	size_t	i;
	size_t	j;
	size_t	dir_len;
	size_t	cmd_len;
	char	*path;

	if (!dir || !cmd)
		return (NULL);
	dir_len = ft_strlen(dir);
	cmd_len = ft_strlen(cmd);
	path = malloc(dir_len + cmd_len + 2);
	if (!path)
		return (NULL);
	i = 0;
	while (i < dir_len)
	{
		path[i] = dir[i];
		i++;
	}
	path[i++] = '/';
	j = 0;
	while (j < cmd_len)
		path[i++] = cmd[j++];
	path[i] = '\0';
	return (path);
}
