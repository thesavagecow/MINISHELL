/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/06 15:27:44 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/06 18:51:24 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// ATTENTION A NE FAIRE QU'UN WRITE PAR COMMANDE

#include "../include/minishell.h"


static int	exec_direct(char *const path,
	char *const argv[], char *const envp[])
{
	execve(path, argv, envp);
	if (errno == ENOENT || errno == ENOTDIR)
		return (perror(argv[0]), 127);
	if (errno == EACCES || errno == EISDIR || errno == ENOEXEC)
		return (perror(argv[0]), 126);
	return (perror(argv[0]), 1);
}

typedef struct s_path_state
{
	int	found_not_exec;
	int	saved_errno;
}	t_path_state;

static int	try_candidate(char *dir, t_path_state *st,
		char *const argv[], char *const envp[])
{
	char	*candidate;

	candidate = join_path(dir, argv[0]);
	if (!candidate)
		return (1);
	execve(candidate, argv, envp);
	if (errno == EACCES || errno == EISDIR || errno == ENOEXEC)
	{
		st->found_not_exec = 1;
		st->saved_errno = errno;
	}
	else if (!st->found_not_exec && errno != ENOENT && errno != ENOTDIR)
		st->saved_errno = errno;
	free(candidate);
	return (0);
}

static int	exec_from_path(char *const argv[], char *const envp[])
{
	char			**paths;
	int				i;
	t_path_state	st;

	paths = get_paths(envp);
	if (!paths)
		return (execve(argv[0], argv, envp), perror(argv[0]), 127); // si on test PATH="" ls
	st.found_not_exec = 0;
	st.saved_errno = 0;
	i = 0;
	while (paths[i])
	{
		if (try_candidate(paths[i], &st, argv, envp))
			return (free_split(paths), 1);
		i++;
	}
	free_split(paths);
	if (st.found_not_exec)
		return (errno = st.saved_errno, perror(argv[0]), 126);
	return (write(2, argv[0], ft_strlen(argv[0])),
		write(2, ": command not found\n", 20), 127);
}

int	exec(t_command *cmd, char *const envp[])
{
	int		ret;

	if (cmd->argv && (!cmd->argv[0] || cmd->argv[0][0] == '\0'))
		return (write(2, ": command not found\n", 20), 127);
	if (ft_strchr(cmd->argv[0], '/'))
		ret = exec_direct(cmd->argv[0], cmd->argv, envp);
	else
		ret = exec_from_path(cmd->argv, envp);
	return (ret);
}