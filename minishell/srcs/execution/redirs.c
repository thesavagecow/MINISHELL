/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirs.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/05 18:21:11 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/06 19:51:44 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

//////////////////////////////////////////////////////////////////////////////
// CLEAN STRUCT
//////////////////////////////////////////////////////////////////////////////
void	free_redirs(t_redir *redirs)
{
	t_redir	*tmp;

	if verif 
	while (redirs)
	{
		tmp = redirs->next;
		if (redirs->type != OP_HEREDOC)
			free(redirs->u_data.target);
		else
			close(redirs->u_data.fd);
		free(redirs);
		redirs = tmp;
	}
}

void	free_command(t_command *cmd)
{
	t_command	*tmp;
	int			i;

	if verif
	while (cmd)
	{
		tmp = cmd->next;
		if (cmd->argv)
		{
			i = 0;
			while (cmd->argv[i])
			{
				free(cmd->argv[i]);
				i++;
			}
			free(cmd->argv);
		}
		free_redirs(cmd->redirs);
		free(cmd);
		cmd = tmp;
	}
}

//////////////////////////////////////////////////////////////////////////////
// REDIRECTIONS DES FDS
	// Pour faire moins de lignes: 
	// une fonction principale redirections qui appelle les deux autres : 
		// une fonction redirection IN
		// une fonction redirection OUT
//////////////////////////////////////////////////////////////////////////////

void	redirections(t_redir *redirs)
{
	int		fd;
	char	*file;

	while (redirs)
	{
		file = redirs->u_data.target;
		if (redirs->type == OP_IN)
		{
			fd = open(file, O_RDONLY);
			if (fd < 0)
				return ; //gerer erreur d'open
			if (dup2(fd, STDIN_FILENO) < 0)
				return ; // gerer erreur dup2
			close(fd);
		}
		else if (redirs->type == OP_OUT)
		{
			fd = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
			if (fd < 0)
				return ; //gerer erreur d'open
			if (dup2(fd, STDOUT_FILENO) < 0)
				return ; // gerer erreur dup2
			close(fd);
		}
		else if (redirs->type == OP_APPEND)
		{
			fd = open(file, O_WRONLY | O_CREAT | O_APPEND, 0644);
			if (fd < 0)
				return ; //gerer erreur d'open
			if (dup2(fd, STDOUT_FILENO) < 0)
				return ; // gerer erreur dup2
			close(fd);
		}
		else if (redirs->type == OP_HEREDOC)
		{
			if (dup2(redirs->u_data.fd, STDIN_FILENO) < 0)
				return ; // gerer erreur dup2
			close(redirs->u_data.fd);
		}
		redirs = redirs->next;
	}
}
//////////////////////////////////////////////////////////////////////////////
// TROUVER ET EXECUTER LES BUILTINS
	// ATTENTION :
 	// les builtins doivent etre gerer directement dans le parent s'ils ne sont pas dans une pipeline
 	// et ils doivent etre gerer dans des childs quand ils sont dans une pipeline
	// ne pas oublier d'ajouter ft_strcmp dans utils
	// verifier que ce sont les bons builtins a gerer 
//////////////////////////////////////////////////////////////////////////////

int	is_builtin(char *cmd)
{
	if (!cmd)
		return (0);
	if (ft_strcmp(cmd, "echo") == 0)
		return (1);
	if (ft_strcmp(cmd, "cd") == 0)
		return (1);
	if (ft_strcmp(cmd, "pwd") == 0)
		return (1);
	if (ft_strcmp(cmd, "export") == 0)
		return (1);
	if (ft_strcmp(cmd, "unset") == 0)
		return (1);
	if (ft_strcmp(cmd, "env") == 0)
		return (1);
	if (ft_strcmp(cmd, "exit") == 0)
		return (1);
	return (0);
}

//////////////////////////////////////////////////////////////////////////////
// EXECUTION
//////////////////////////////////////////////////////////////////////////////

void	execute_command(t_command *cmd, const char **envp)
{
	pid_t	pid;

	if (!cmd)
		// attention aux retours erreurs 
	if (is_builtin(cmd->argv[0]) && cmd->next == NULL)
		exec(cmd->argv[0], envp);
	else
	{
		pid = fork();
		if (pid == 0)
		{
			redirections(cmd->redirs);
			exec(cmd, envp);
		}
		exec_standart(cmd->argv[0]);
	}
}

int	count_pipe(t_command *cmd)
{
	int	count;
	if (!cmd || !cmd->next)
		return (0);
	while (cmd)
	{
		count++;
		cmd = cmd->next;
	}
	return (count - 1);
}

int parent_process()
{
	int	pipe_fd[2];

}
