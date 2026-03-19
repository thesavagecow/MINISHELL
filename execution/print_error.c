/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_error.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 17:07:51 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/19 17:07:51 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

// redir
t_redir *get_redir_index(t_command *cmd, int index)
{
    t_redir *err_redir;
    int i;

    i = 0;
    err_redir = cmd->redirs;
    while (err_redir)
    {
        if (i == index)
            return (err_redir); 
        err_redir = err_redir->next;
        i++;
    }
    return (NULL);
}

void print_redir_error(t_redir_error *err, t_command *cmd)
{
    t_redir *redir;
    int index;

    if (err->type == REDIR_ERR_IO)
        index = err->io.redir_index;
    else 
        index = err->redir_index;
    redir = get_redir_index(cmd, index);
    if (!redir)
        return;
    if (err->type == REDIR_ERR_IO)
        fprintf(stderr, "minishell: %s: %s\n", 
            redir->u_data.target,
            strerror(err->io.err_no));
    else if (err->type == REDIR_ERR_AMBIGUOUS)
        fprintf(stderr, "minishell: %s: ambiguous redirect\n", 
        redir->u_data.target);
}

// exec
t_command *get_exec_index(t_command *cmd, int index)
{
    int i;

    i = 0;
    while(cmd)
    {
        if (i == index)
            return (cmd);
        cmd = cmd->next;
        i++;
    }
    return (NULL);
}

void print_exec_error(t_exec_error *err, t_command *cmd)
{
    t_command *err_cmd;
    int index;

    if (err->type == EXEC_ERR_SYS)
        index = err->sys.cmd_index;
    else
        index = err->cmd_index;
    err_cmd = get_exec_index(cmd, index);
    if (!err_cmd || !err_cmd->argv || !err_cmd->argv[0])
        return;
    if (err->type == EXEC_ERR_CMD_NOT_FOUND)
        fprintf(stderr, "minishell: %s: command not found\n", 
            err_cmd->argv[0]);
    else if (err->type == EXEC_ERR_NO_SUCH_FILE)
        fprintf(stderr, "minishell: %s: No such file or directory\n", 
            err_cmd->argv[0]);
    else if (err->type == EXEC_ERR_PERMISSION)
        fprintf(stderr, "minishell: %s: Permission denied\n", 
            err_cmd->argv[0]);
    else if (err->type == EXEC_ERR_IS_DIR)
        fprintf(stderr, "minishell: %s: Is a directory\n", 
            err_cmd->argv[0]);
    else if (err->type == EXEC_ERR_SYS)
        fprintf(stderr, "minishell: %s: %s\n", 
            err_cmd->argv[0], strerror(err->sys.err_no));
    else if (err->type == EXEC_ERR_NOMEM)
            fprintf(stderr, "minishell: memory allocation error\n");
}