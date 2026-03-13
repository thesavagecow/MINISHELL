/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirs.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/05 18:21:11 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/13 18:59:46 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

////////////////////////////////////////////////////////////////////////////////
// GENERALE
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
// Attention je dois stocker envp dans une liste chainée de string pour ne pas
	//modifier directement le envp (voir fichier builtin)
	// peut-etre faire une structure avec : 
		// shell->env
		// shell->command
		// shell->status
		// shell->redirs
////////////////////////////////////////////////////////////////////////////////






////////////////////////////////////////////////////////////////////////////////
// CLEAN STRUCT
////////////////////////////////////////////////////////////////////////////////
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

////////////////////////////////////////////////////////////////////////////////
// REDIRECTIONS DES FDS
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
// Pour faire moins de lignes: 
	// une fonction principale redirections qui appelle les deux autres : 
	// une fonction redirection IN
	// une fonction redirection OUT
////////////////////////////////////////////////////////////////////////////////
void	redirections(t_redir *redirs)
{
	int		fd;
	char	*file;

	while (redirs)
	{
		file = redirs->target;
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
			if (dup2(redirs->fd, STDIN_FILENO) < 0)
				return ; // gerer erreur dup2
			close(redirs->fd);
		}
		redirs = redirs->next;
	}
}

////////////////////////////////////////////////////////////////////////////////
// BUILTINS
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
// les builtins doivent etre gerer directement dans le parent s'ils ne sont pas dans une pipeline
	// et ils doivent etre gerer dans des childs quand ils sont dans une pipeline
// implémentation de tous les builtins (gestion des erreurs etc...);
////////////////////////////////////////////////////////////////////////////////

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

int execute_builtin(t_command *cmd, char **envp)
{
	if (ft_strcmp(cmd[0], "echo") == 0)
		return (builtin_echo(cmd->argv));
	if (ft_strcmp(cmd[0], "cd") == 0)
		return (builtin_cd(cmd->argv));
	if (ft_strcmp(cmd[0], "pwd") == 0)
		return (builtin_pwd());
	if (ft_strcmp(cmd[0], "export") == 0)
		return (builtin_export(cmd->argv));
	if (ft_strcmp(cmd[0], "unset") == 0)
		return (builtin_unset(cmd->argv));
	if (ft_strcmp(cmd[0], "env") == 0)
		return (builtin_env(envp));
	if (ft_strcmp(cmd[0], "exit") == 0)
		return (builtin_exit(cmd->argv));
	return (1);
}

////////////////////////////////////////////////////////////////////////////////
// EXECUTION
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
// une fonction exec_one_command = pour une commande (si c un builtin exec direct 
	//dans parent, sinon dans enfant)
// une fonction exec_multi_commnd pour +sieurs commandes donc pipeline
	// reverifier toute la fonction et les retours et surout la fermeture des fd !! 
////////////////////////////////////////////////////////////////////////////////
int exec_one_cmd(t_command *cmd, char **envp)
{
	pid_t pid;
	int status; // voir pour une variable globale ?

	if (is_builtin(cmd->argv[0]))
	{
		redirections(cmd->redirs);
		return (exec_builtin(cmd));
	}
	// implementer l'enfant en veillant a la strat des exits, retour status et waitpid
	pid = fork();
	if (pid < 0)
	{
		perror("fork");
		return (1);
	}
	if (pid == 0)
	{
		redirections(cmd->redirs);
		exec(cmd, envp);
		exit (1); // changer pour ne pas utiliser l'exit
	}
	waitpid(pid, &status, 0);
	return (WEXITSTATUS(status));
}

int exec_multi_commands(t_command *cmd, char **envp)
{
	int pipefd[2];
	int prev_fd = -1;
	pid_t pid;

	while (cmd)
	{
		pipe(pipefd);
		pid = fork ();
		if (pid < 0)
		{
			perror("fork");
			return (1);
		}
		if (pid == 0)
		{
			if (prev_fd != -1)
				dup2(prev_fd, STDIN_FILENO);
			if (cmd->next)
				dup2(pipefd[1], STDOUT_FILENO);
			close(pipefd[0]);
			redirections (cmd->redirs);
			if (is_builtin(cmd->argv[0]))
				execute_builtin(cmd, envp);
			else
				exec(cmd, envp);
			// faire une verif si ca echoue ? 
		}
		close(pipefd[1]);
		if (prev_fd != -1)
			close(prev_fd);
		if (cmd->next)
			prev_fd = pipefd[0];
		cmd = cmd->next;
	}
	wait_all_children(); // implementer la fontion d'attente
	return (0);
}

int execute(t_command *cmd, char **envp)
{
	if (!cmd)
		return (0);
	if (!cmd->next)
		return (exec_one_cmd(cmd, envp));
	return (exec_multi_commands(cmd, envp));
}


////////////////////////////////////////////////////////////////////////////////
// TRASH
////////////////////////////////////////////////////////////////////////////////
/*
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

// count pipe est optionnel, je peux iterer sur cmd et creer des pipes dynamiquement

int	count_pipe(t_command *cmd)
{
	int	count;

	count = 0; 
	if (!cmd || !cmd->next)
		return (0);
	while (cmd)
	{
		count++;
		cmd = cmd->next;
	}
	return (count - 1);
} */


