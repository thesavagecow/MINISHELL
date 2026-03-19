/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 17:05:45 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/19 17:05:45 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

void free_env(t_env *env)
{
    t_env *tmp;

    if (!env)
        return ;
    while (env)
    {
        tmp = env->next;
        free(env->name);
        free(env->value);
        free(env);
        env = tmp;
    }
}

void free_tab(char **tab)
{
    int i; 

    if (!tab)
        return ;
    i = 0; 
    while (tab[i])
    {
        free(tab[i]);
        i++;
    }
    free(tab);
}

void	free_redirs(t_redir *redirs)
{
	t_redir	*tmp;
	
	if (!redirs)
        return ;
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

	if (!cmd)
        return ;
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