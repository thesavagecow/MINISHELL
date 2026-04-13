/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlabrous <jlabrous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 23:30:28 by jlabrous          #+#    #+#             */
/*   Updated: 2026/04/13 17:33:56 by jlabrous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heredoc.h"

static int	expand_status(int status, char **result, t_heredoc_error *err)
{
	char	*str;
	char	*tmp;

	str = ft_itoa(status);
	if (!str)
		return (err->type = HEREDOC_ERR_NOMEM, err->saved_errno = errno, 1);
	tmp = ft_strjoin(*result, str);
	free(str);
	if (!tmp)
		return (err->type = HEREDOC_ERR_NOMEM, err->saved_errno = errno, 1);
	free(*result);
	*result = tmp;
	return (0);
}

static int	expand_var(char **pos, t_shell *shell, char **result,
		t_heredoc_error *err)
{
	char	*start;
	char	*name;
	char	*tmp;
	t_env	*var;

	start = *pos;
	while (**pos && (ft_isalnum(**pos) || **pos == '_'))
		(*pos)++;
	name = ft_substr(start, 0, *pos - start);
	if (!name)
		return (err->type = HEREDOC_ERR_NOMEM, err->saved_errno = errno, 1);
	var = *(shell->env);
	while (var && ft_strncmp(var->name, name, ft_strlen(name) + 1))
		var = var->next;
	free(name);
	if (!var || !var->value)
		return (0);
	tmp = ft_strjoin(*result, var->value);
	if (!tmp)
		return (err->type = HEREDOC_ERR_NOMEM, err->saved_errno = errno, 1);
	free(*result);
	*result = tmp;
	return (0);
}

static int	expand_dollar(char **pos, t_shell *shell, char **result,
		t_heredoc_error *err)
{
	char	*tmp;

	(*pos)++;
	if (**pos == '?')
		return ((*pos)++, expand_status(shell->last_status, result, err));
	if (**pos != '\0' && (ft_isalnum(**pos) || **pos == '_'))
		return (expand_var(pos, shell, result, err));
	tmp = ft_strjoin(*result, "$");
	if (!tmp)
		return (err->type = HEREDOC_ERR_NOMEM, err->saved_errno = errno, 1);
	free(*result);
	*result = tmp;
	return (0);
}

static int	append_chunk(char *start, char *end, char **result,
		t_heredoc_error *err)
{
	char	*chunk;
	char	*tmp;

	chunk = ft_substr(start, 0, end - start);
	if (!chunk)
		return (err->type = HEREDOC_ERR_NOMEM, err->saved_errno = errno, 1);
	tmp = ft_strjoin(*result, chunk);
	free(chunk);
	if (!tmp)
		return (err->type = HEREDOC_ERR_NOMEM, err->saved_errno = errno, 1);
	free(*result);
	*result = tmp;
	return (0);
}

char	*expand_heredoc_line(char *line, t_shell *shell, t_heredoc_error *err)
{
	char	*result;
	char	*start;

	result = ft_strdup("");
	if (!result)
		return (err->type = HEREDOC_ERR_NOMEM, err->saved_errno = errno, NULL);
	while (*line)
	{
		start = line;
		while (*line && *line != '$')
			line++;
		if (append_chunk(start, line, &result, err))
			return (free(result), NULL);
		if (*line == '$' && expand_dollar(&line, shell, &result, err))
			return (free(result), NULL);
	}
	return (result);
}
