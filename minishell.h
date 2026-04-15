/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 04:23:38 by jlabrous          #+#    #+#             */
/*   Updated: 2026/04/15 16:28:52 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <signal.h>
# include "utils/utils.h"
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
	char	*current_line;
}	t_shell;

/* --- SIGNALS --- */

void	setup_interactive_signals(void);
void	setup_heredoc_signals(void);

/* --- MAIN_UTILS --- */

char	**default_env(void);
void	set_shlvl(t_env *env);
void	replace_endl_line(char **line);

/* --- HANDLE --- */

int		handle_line(char *line, t_shell *shell);

#endif
