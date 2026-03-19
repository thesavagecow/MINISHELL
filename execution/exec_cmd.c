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

int errno_to_bash_code(int err)
{
    if (err == ENOENT || err == ENOTDIR)
		return (127);
	if (err == EACCES || err == EISDIR || err == ENOEXEC)
		return (126);
    return (1);
}

typedef struct s_path_state
{
	int	found_not_exec;
	int	saved_errno;
}	t_path_state;

static int	try_candidate(char *dir, t_path_state *st,
		char **const argv, char **const envp, int cmd_index, t_exec_error *err)
{
	char	*candidate;

	candidate = join_path(dir, argv[0]);
	if (!candidate)
    {
        err->type = EXEC_ERR_NOMEM;
        err->cmd_index = cmd_index;
        return (2);
    }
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

static int	exec_from_path(char **const argv, t_env *env, int cmd_index,
    t_exec_error *err)
{
	char			**paths;
    char            **envp;
	int				i;
    int             ret;
	t_path_state	st;

    paths = NULL;
    envp = convert_list_to_tab(env);
    ret = 0;
    if (!envp)
    {
        err->type = EXEC_ERR_NOMEM;
        err->cmd_index = cmd_index;
        return (1);
    }
	paths = get_paths(envp);
	if (!paths)
    {
        execve(argv[0], argv, envp); // on teste PATH=""
        err->type = EXEC_ERR_SYS;
        err->sys.cmd_index = cmd_index;
        err->sys.syscall = SYSCALL_EXECVE;
        err->sys.err_no = errno;
        free_tab(envp);
	    return (errno_to_bash_code(errno));

    }
	st.found_not_exec = 0;
	st.saved_errno = 0;
	i = 0;
	while (paths[i])
	{
        ret = try_candidate(paths[i], &st, argv, envp, cmd_index, err);
		if (ret == 2)
			return (free_tab(paths), free_tab(envp), 1);
		i++;
	}
	free_tab(paths);
	if (st.found_not_exec)
    {
        err->type = EXEC_ERR_SYS;
        err->sys.cmd_index = cmd_index;
        err->sys.syscall = SYSCALL_EXECVE;
        err->sys.err_no = st.saved_errno;
        free_tab(envp);
	    return (errno_to_bash_code(st.saved_errno));

    }
	err->type = EXEC_ERR_CMD_NOT_FOUND;
    err->cmd_index = cmd_index;
    free_tab(envp);
    return (127);
}

static int	exec_direct(char *const path,
	char **const argv, t_env *env, int cmd_index, t_exec_error *err)
{
    char **envp;

    envp = convert_list_to_tab(env);
    if (!envp)
    {
        err->type = EXEC_ERR_NOMEM;
        err->cmd_index = cmd_index;
        return (1);
    }
	execve(path, argv, envp);
    err->type = EXEC_ERR_SYS;
    err->sys.cmd_index = cmd_index;
    err->sys.syscall = SYSCALL_EXECVE;
    err->sys.err_no = errno;
    free_tab(envp);
	return (errno_to_bash_code(errno));
}

int	exec(t_command *cmd, t_env *env, int cmd_index, t_exec_error *err)
{
	if (!cmd->argv || !cmd->argv[0] || cmd->argv[0][0] == '\0')
    {
        err->type = EXEC_ERR_CMD_NOT_FOUND;
        err->cmd_index = cmd_index;
        return (127);
    }
	if (ft_strchr(cmd->argv[0], '/'))
		return (exec_direct(cmd->argv[0], cmd->argv, env, cmd_index, err));
	return (exec_from_path(cmd->argv, env, cmd_index, err));
}
