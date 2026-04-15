/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 13:38:43 by jlabrous          #+#    #+#             */
/*   Updated: 2026/04/15 16:28:52 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.h"

size_t	gnl_strlen(char *s)
{
	size_t	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i])
		i++;
	return (i);
}

char	*gnl_strchr(char *s, int c)
{
	size_t	i;

	if (!s)
		return (NULL);
	i = 0;
	while (s[i])
	{
		if (s[i] == (char)c)
			return (&s[i]);
		i++;
	}
	if (c == '\0')
		return (&s[i]);
	return (NULL);
}

static int	gnl_grow(char **stash, size_t *cap, size_t need, size_t len)
{
	char	*new_stash;
	size_t	i;
	size_t	ncap;

	if (*cap == 0)
		ncap = 128;
	else
		ncap = *cap;
	while (ncap < need)
		ncap *= 2;
	new_stash = (char *)malloc((ncap + 1) * sizeof(char));
	if (!new_stash)
		return (0);
	i = 0;
	while (i < len)
	{
		new_stash[i] = (*stash)[i];
		i++;
	}
	new_stash[i] = '\0';
	free(*stash);
	*stash = new_stash;
	*cap = ncap;
	return (1);
}

int	gnl_append(char **stash, size_t *len, size_t *cap, char *buf)
{
	size_t	rd;
	size_t	need;
	size_t	i;

	rd = gnl_strlen(buf);
	need = *len + rd;
	if (need >= *cap)
	{
		if (!gnl_grow(stash, cap, need, *len))
			return (0);
	}
	i = 0;
	while (i < rd)
	{
		(*stash)[*len + i] = buf[i];
		i++;
	}
	*len += rd;
	(*stash)[*len] = '\0';
	return (1);
}
