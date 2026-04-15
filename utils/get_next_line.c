/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 13:38:32 by jlabrous          #+#    #+#             */
/*   Updated: 2026/04/15 16:28:52 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"

static void	gnl_clear(char **stash, size_t *len, size_t *cap)
{
	free(*stash);
	*stash = NULL;
	*len = 0;
	*cap = 0;
}

static int	read_to_stash(int fd, char **stash, size_t *len, size_t *cap)
{
	char	*buf;
	ssize_t	r;

	r = 1;
	buf = (char *)malloc(BUFFER_SIZE + 1);
	if (buf == NULL)
		return (0);
	while (r > 0 && !gnl_strchr(*stash, '\n'))
	{
		r = read(fd, buf, BUFFER_SIZE);
		if (r < 0)
			return (free(buf), 0);
		if (r == 0)
			break ;
		buf[r] = '\0';
		if (!gnl_append(stash, len, cap, buf))
			return (free(buf), 0);
	}
	return (free(buf), 1);
}

static char	*extract_line(char *stash)
{
	char	*line;
	size_t	i;

	if (!stash || !stash[0])
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	line = (char *)malloc((i + 1) * sizeof(char));
	if (!line)
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
	{
		line[i] = stash[i];
		i++;
	}
	if (stash[i] == '\n')
		line[i++] = '\n';
	line[i] = '\0';
	return (line);
}

static void	shift_stash(char *stash, size_t *len)
{
	size_t	i;
	size_t	j;

	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	j = 0;
	while (stash[i + j])
	{
		stash[j] = stash[i + j];
		j++;
	}
	stash[j] = '\0';
	*len = j;
}

char	*get_next_line(int fd)
{
	static char		*stash;
	static size_t	len;
	static size_t	cap;
	char			*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (gnl_clear(&stash, &len, &cap), NULL);
	if (!read_to_stash(fd, &stash, &len, &cap))
		return (gnl_clear(&stash, &len, &cap), NULL);
	if (!stash || !stash[0])
		return (gnl_clear(&stash, &len, &cap), NULL);
	line = extract_line(stash);
	if (!line)
		return (gnl_clear(&stash, &len, &cap), NULL);
	shift_stash(stash, &len);
	if (len == 0)
		gnl_clear(&stash, &len, &cap);
	return (line);
}
