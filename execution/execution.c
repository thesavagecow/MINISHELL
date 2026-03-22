/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/13 18:15:49 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/13 18:15:49 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

int add_var_local(t_env **env, char *str)
{
    t_env *new;
    char *name;
    char *value;

    name = extract_name(str);
    new = NULL;
    if (!name)
        return (1);
    value = extract_value(str);
    if (!value)
        return (free(name), 1);
    if (!verif_name(name))
        return (fprintf(stderr, "minishell: %s: command not found\n", name), free(value), free(name), 127);
    if (verif_name_in_env(*env, name))
        replace_value_env(*env, name, value);
    else
    {
        new = new_env_node(name, value);
        if (!new)
            return (free(name), free(value), 1);
        new->exported = false;
        add_back(env, new);
    }
    free(name);
    free(value);
    return (0);
}

int wait_all_children_return_last(void)
{
    int status;
    int last_exit = 0;
    
    while (wait(&status) > 0 || errno == EINTR)
    {
        if (WIFEXITED(status))
            last_exit = WEXITSTATUS(status);
        if (WIFSIGNALED(status))
           last_exit = WTERMSIG(status) + 128;
    }
    return last_exit;
}

int exec_one_cmd(t_command *cmd, t_shell *shell)
{
	pid_t pid;
	int status;
    int ret;
    t_redir_error err_redir;
    t_exec_error err_exec;

    init_err_redir(&err_redir);
    init_err_exec(&err_exec);
    if (!cmd->argv || !cmd->argv[0])
        return (1);
    if (is_builtin(cmd->argv[0]))
        return (exec_one_builtin_safety(cmd, shell, &err_redir));
    signals_setup_mode_execution();
    pid = fork();
	if (pid < 0)
	{
		perror("minishell: fork");
        signals_setup_mode_prompt();
		return (1);
	}
	if (pid == 0)
	{
        signals_setup_mode_child();
		if (cmd->redirs && redirections(cmd->redirs, &err_redir))
        {
            print_redir_error(&err_redir, cmd);
            exit(1);
        }
		ret = exec(cmd, *(shell->env), 0, &err_exec);
        if (ret != 0)
        {
            print_exec_error(&err_exec, cmd);
            exit (ret);
        }
	}
	waitpid(pid, &status, 0);
    signals_setup_mode_prompt();
    if (WIFEXITED(status))
	    return (WEXITSTATUS(status));
    if (WIFSIGNALED(status))
        return (WTERMSIG(status) + 128);
    return (0);
}

int exec_multi_commands(t_command *cmd, t_shell *shell)
{
	int pipefd[2];
	int prev_fd = -1;
	pid_t pid;
    t_redir_error   err_redir;
    t_exec_error    err_exec;
    t_command *first_cmd;
    int index;
    int ret;
    int last_status;

    index = 0;
    ret = 0;
    init_err_redir(&err_redir);
    init_err_exec(&err_exec);
    first_cmd = cmd;
    signals_setup_mode_execution();
	while (cmd)
	{
		if (cmd->next && pipe(pipefd) < 0)
        {
            perror("minishell: pipe");
            signals_setup_mode_prompt();
            return (1);
        }
		pid = fork ();
		if (pid < 0)
		{
            if (cmd->next)
            {
                close(pipefd[0]);
                close(pipefd[1]);
            }
            if (prev_fd != -1)
                close(prev_fd);
			perror("fork");
            signals_setup_mode_prompt();
			return (1);
		}
		if (pid == 0)
		{
            signals_setup_mode_child();
			if (prev_fd != -1)
            {
                if (dup2(prev_fd, STDIN_FILENO) < 0)
                {
                    err_exec.type = EXEC_ERR_SYS;
                    err_exec.sys.cmd_index = index;
                    err_exec.sys.syscall = SYSCALL_DUP2; // à voir si ca sert ?
                    err_exec.sys.err_no = errno;
                    print_exec_error(&err_exec, first_cmd);
                    exit(errno_to_bash_code(errno));
                }
            }
			if (cmd->next)
            {
                if (dup2(pipefd[1], STDOUT_FILENO) < 0)
                {
                    err_exec.type = EXEC_ERR_SYS;
                    err_exec.sys.cmd_index = index;
                    err_exec.sys.syscall = SYSCALL_DUP2; // à voir si ca sert ?
                    err_exec.sys.err_no = errno;
                    print_exec_error(&err_exec, first_cmd);
                    exit(errno_to_bash_code(errno));
                }
                close(pipefd[0]);
                close(pipefd[1]);
            }
            if (prev_fd != -1)
                close(prev_fd);
			if (cmd->redirs && redirections(cmd->redirs, &err_redir))
            {
                print_redir_error(&err_redir, cmd);
                exit(1);
            }
			if (is_builtin(cmd->argv[0]))
				exit (execute_builtin(cmd, shell));
			ret = exec(cmd, *(shell->env), index, &err_exec);
            if (ret != 0)
                print_exec_error(&err_exec, first_cmd);
            exit(ret);
        }
		if (prev_fd != -1)
			close(prev_fd);
		if (cmd->next)
        {
            prev_fd = pipefd[0];
            close(pipefd[1]);
        }
		cmd = cmd->next;
        index++;
	}
    last_status = wait_all_children_return_last();
    signals_setup_mode_prompt();
	return (last_status);
}

int program_principal(t_command *cmd, t_shell *shell)
{
	if (!cmd)
		return (0);
    if (cmd->argv && cmd->argv[0] &&
        ft_strchr(cmd->argv[0], '=') && !cmd->argv[1])
    {
        shell->last_status = add_var_local(shell->env, cmd->argv[0]);
        return (shell->last_status);
    }
	if (!cmd->next)
        shell->last_status = exec_one_cmd(cmd, shell);
    else
        shell->last_status = exec_multi_commands(cmd, shell);
    return (shell->last_status);
}
