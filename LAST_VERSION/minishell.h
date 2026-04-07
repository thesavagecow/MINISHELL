/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 04:23:38 by jlabrous          #+#    #+#             */
/*   Updated: 2026/04/07 10:38:12 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <signal.h>
# include "libft/libft.h"
# include <readline/readline.h>

extern volatile sig_atomic_t	g_signal;

typedef struct s_env
{
	char			*name;
	char			*value;
	bool			exported;
	struct s_env	*next;
}	t_env;

typedef struct s_shell
{
	t_env	**env;
	int		exit;
	int		last_status;
}	t_shell;

/* --- SIGNALS --- */

void	setup_interactive_signals(void);
void	setup_heredoc_signals(void);

#endif
