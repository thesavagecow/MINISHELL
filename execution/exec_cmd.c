/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 17:12:08 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/19 17:12:08 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

static int	try_candidate(char *dir, t_path_state *st,
		char **const argv, t_exec *struct_exec)
{
	char	*candidate;

	candidate = join_path(dir, argv[0]);
	if (!candidate)
	{
		struct_exec->err->type = EXEC_ERR_NOMEM;
		struct_exec->err->cmd_index = struct_exec->cmd_index;
		return (2);
	}
	execve(candidate, argv, struct_exec->envp);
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

static int	loop_in_paths(char **const argv, t_path_state *st, char **paths,
	t_exec *struct_exec)
{
	int	i;
	int	ret;

	i = 0;
	ret = 0;
	st->found_not_exec = 0;
	st->saved_errno = 0;
	while (paths[i])
	{
		ret = try_candidate(paths[i], st, argv, struct_exec);
		if (ret == 2)
			return (free_tab(paths), free_tab(struct_exec->envp), 1);
		i++;
	}
	free_tab(paths);
	if (st->found_not_exec)
	{
		struct_err_execve(struct_exec, st->saved_errno);
		free_tab(struct_exec->envp);
		return (errno_to_bash_code(st->saved_errno));
	}
	struct_exec->err->type = EXEC_ERR_CMD_NOT_FOUND;
	struct_exec->err->cmd_index = struct_exec->cmd_index;
	free_tab(struct_exec->envp);
	return (127);
}

static int	exec_from_path(char **const argv, t_exec *struct_exec)
{
	char			**paths;
	t_path_state	st;

	paths = NULL;
	paths = get_paths(struct_exec->envp);
	if (!paths)
	{
		execve(argv[0], argv, struct_exec->envp);
		st.saved_errno = errno;
		struct_err_execve(struct_exec, st.saved_errno);
		free_tab(struct_exec->envp);
		return (errno_to_bash_code(st.saved_errno));
	}
	return (loop_in_paths(argv, &st, paths, struct_exec));
}

static int	exec_direct(t_command *cmd, t_exec *struct_exec)
{
	int	err;

	execve(cmd->argv[0], cmd->argv, struct_exec->envp);
	err = errno;
	struct_err_execve(struct_exec, err);
	free_tab(struct_exec->envp);
	return (errno_to_bash_code(err));
}

int	exec(t_command *cmd, t_env *env, int cmd_index, t_exec_error *err)
{
	t_exec	struct_exec;
	char	**envp;

	envp = NULL;
	if (!cmd->argv || !cmd->argv[0] || cmd->argv[0][0] == '\0')
	{
		err->type = EXEC_ERR_CMD_NOT_FOUND;
		err->cmd_index = cmd_index;
		return (127);
	}
	envp = convert_list_to_tab_for_env(env);
	if (!envp)
	{
		err->type = EXEC_ERR_NOMEM;
		err->cmd_index = cmd_index;
		return (1);
	}
	struct_exec.err = err;
	struct_exec.cmd_index = cmd_index;
	struct_exec.envp = envp;
	if (ft_strchr(cmd->argv[0], '/'))
		return (exec_direct(cmd, &struct_exec));
	return (exec_from_path(cmd->argv, &struct_exec));
}
