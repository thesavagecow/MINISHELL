/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/07 09:52:28 by lporrett          #+#    #+#             */
/*   Updated: 2026/04/07 10:30:43 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static void	ft_save_free(char **ptr)
{
	if (ptr && *ptr)
	{
		free(*ptr);
		*ptr = NULL;
	}
}

static char	*ft_buff_to_stock(char *stock, char *buff)
{
	char	*new_stock;
	size_t	len_stock;
	size_t	len_buff;
	size_t	len;

	if (buff == NULL)
		return (stock);
	if (stock != NULL)
		len_stock = ft_strlen(stock);
	else
		len_stock = 0;
	len_buff = ft_strlen(buff);
	len = len_stock + len_buff;
	new_stock = malloc(len + 1);
	if (new_stock == NULL)
		return (NULL);
	if (stock != NULL)
	{
		ft_memcpy(new_stock, stock, len_stock);
		free(stock);
	}
	if (len_buff != 0)
		ft_memcpy(new_stock + len_stock, buff, len_buff);
	new_stock[len] = '\0';
	return (new_stock);
}

static int	ft_extract_line(char **ptr_stock)
{
	char	*new_line;
	char	*rest;

	if (ptr_stock == NULL || *ptr_stock == NULL)
		return (0);
	new_line = ft_strchr(*ptr_stock, '\n');
	if (new_line == NULL)
	{
		ft_save_free(ptr_stock);
		return (0);
	}
	rest = ft_strdup(new_line + 1);
	if (rest == NULL)
	{
		ft_save_free(ptr_stock);
		return (0);
	}
	free(*ptr_stock);
	*ptr_stock = rest;
	return (1);
}

struct s_dl{
	char	*line;
	char	*new_line;
	size_t	len;
};

static char	*ft_display_line(char **ptr_stock, char **ptr_buff, ssize_t read_bytes)
{
	struct s_dl	t;

	if (ptr_stock == NULL || *ptr_stock == NULL)
		return (ft_save_free(ptr_buff), NULL);
	if (**ptr_stock != 0 && read_bytes == 0 && !ft_strchr(*ptr_stock, '\n'))
	{
		t.line = ft_strdup(*ptr_stock);
		ft_save_free(ptr_stock);
		ft_save_free(ptr_buff);
		return (t.line);
	}
	t.new_line = ft_strchr(*ptr_stock, '\n');
	if (t.new_line != NULL)
	{
		t.len = (size_t)(t.new_line - *ptr_stock) + 1;
		t.line = ft_substr(*ptr_stock, 0, t.len);
		if (t.line == NULL)
			return (ft_save_free(ptr_stock), NULL);
		if (ft_extract_line(ptr_stock) == 0)
			return (free(t.line), NULL);
		return (t.line);
	}
	ft_save_free(ptr_stock);
	ft_save_free(ptr_buff);
	return (NULL);
}

struct	s_gnl{
	char		*buff;
	ssize_t		read_bytes;
	char		*save_stock;
};

char	*get_next_line(int fd)
{
	struct s_gnl	t;
	static char		*stock;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	t.read_bytes = 1;
	while (t.read_bytes > 0 && (!stock || !ft_strchr(stock, '\n')))
	{
		t.buff = malloc(BUFFER_SIZE + 1);
		if (t.buff == NULL)
			return (ft_save_free(&stock), NULL);
		t.read_bytes = read(fd, t.buff, BUFFER_SIZE);
		if (t.read_bytes < 0)
			return (ft_save_free(&stock), ft_save_free(&t.buff), NULL);
		t.buff[t.read_bytes] = '\0';
		if (t.read_bytes == 0)
			break ;
		t.save_stock = ft_buff_to_stock(stock, t.buff);
		if (t.save_stock == NULL)
			return (ft_save_free(&t.buff), ft_save_free(&stock), NULL);
		stock = t.save_stock;
		free(t.buff);
	}
	return (ft_display_line(&stock, &t.buff, t.read_bytes));
}
