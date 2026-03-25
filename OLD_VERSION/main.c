/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/19 18:07:36 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/19 18:07:36 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution/execution.h"

#define MAX_TOKENS 128

static int	is_space(char c)
{
	return (c == ' ' || c == '\t');
}

static char	*dup_slice(const char *src, int start, int end)
{
	int		len;
	char	*s;
	int		i;

	len = end - start;
	s = malloc(len + 1);
	if (!s)
		return (NULL);
	i = 0;
	while (i < len)
	{
		s[i] = src[start + i];
		i++;
	}
	s[len] = '\0';
	return (s);
}

static char	**tokenize(const char *line)
{
	char	*tokens[MAX_TOKENS];
	int		n;
	int		i;
	int		start;
	char	**result;
	int		j;

	n = 0;
	i = 0;
	while (line[i])
	{
		if (is_space(line[i]))
		{
			i++;
			continue ;
		}
		if ((line[i] == '>' && line[i + 1] == '>')
			|| (line[i] == '<' && line[i + 1] == '<'))
		{
			tokens[n++] = dup_slice(line, i, i + 2);
			i += 2;
		}
		else if (line[i] == '>' || line[i] == '<' || line[i] == '|')
		{
			tokens[n++] = dup_slice(line, i, i + 1);
			i++;
		}
		else
		{
			start = i;
			while (line[i] && !is_space(line[i])
				&& line[i] != '>' && line[i] != '<' && line[i] != '|')
			{
				if (line[i] == '\'')
				{
					i++;
					while (line[i] && line[i] != '\'')
						i++;
					if (line[i] == '\'')
						i++;
				}
				else if (line[i] == '"')
				{
					i++;
					while (line[i] && line[i] != '"')
						i++;
					if (line[i] == '"')
						i++;
				}
				else
					i++;
			}
			tokens[n++] = dup_slice(line, start, i);
		}
		if (n >= MAX_TOKENS - 1)
			break ;
	}
	tokens[n] = NULL;
	result = malloc(sizeof(char *) * (n + 1));
	if (!result)
		return (NULL);
	j = 0;
	while (j <= n)
	{
		result[j] = tokens[j];
		j++;
	}
	return (result);
}

static t_redir	*new_redir(t_operator_type type, char *target)
{
	t_redir	*r;

	r = malloc(sizeof(t_redir));
	if (!r)
		return (NULL);
	r->type = type;
	r->u_data.target = ft_strdup(target);
	r->next = NULL;
	return (r);
}

static void	append_redir(t_redir **head, t_redir *r)
{
	t_redir	*cur;

	if (!*head)
	{
		*head = r;
		return ;
	}
	cur = *head;
	while (cur->next)
		cur = cur->next;
	cur->next = r;
}

static t_command	*finalize_cmd(char **argv, int argc,
	t_redir *pending, t_command *prev)
{
	t_command	*cmd;
	int			k;

	cmd = malloc(sizeof(t_command));
	if (!cmd)
		return (NULL);
	cmd->argv = malloc(sizeof(char *) * (argc + 1));
	if (!cmd->argv)
		return (free(cmd), NULL);
	k = 0;
	while (k < argc)
	{
		cmd->argv[k] = ft_strdup(argv[k]);
		k++;
	}
	cmd->argv[argc] = NULL;
	cmd->redirs = pending;
	cmd->next = NULL;
	if (prev)
		prev->next = cmd;
	return (cmd);
}

/*
** Les redirs sont accumulées dans 'pending' au fil des tokens,
** qu'elles soient avant ou après le nom de commande.
** La commande n'est finalisée que sur '|' ou en fin de tokens.
** Ainsi, 'cat < file | grep foo' et '< file cat' sont correctement parsés.
*/
static t_command	*build_commands(char **tokens)
{
	t_command		*head;
	t_command		*cur;
	t_command		*new_cmd;
	t_redir			*pending;
	t_redir			*r;
	char			*argv[MAX_TOKENS];
	int				argc;
	int				i;
	t_operator_type	type;

	head = NULL;
	cur = NULL;
	pending = NULL;
	argc = 0;
	i = 0;
	while (tokens[i])
	{
		if (ft_strcmp(tokens[i], "|") == 0)
		{
			if (argc == 0)
			{
				fprintf(stderr, "minishell: syntax error near '|'\n");
				return (free_redirs(pending), free_command(head), NULL);
			}
			new_cmd = finalize_cmd(argv, argc, pending, cur);
			if (!new_cmd)
				return (free_redirs(pending), free_command(head), NULL);
			pending = NULL;
			if (!head)
				head = new_cmd;
			cur = new_cmd;
			argc = 0;
			i++;
		}
		else if (ft_strcmp(tokens[i], "<<") == 0)
		{
			fprintf(stderr, "minishell: heredoc not supported in test\n");
			return (free_redirs(pending), free_command(head), NULL);
		}
		else if (ft_strcmp(tokens[i], "<") == 0
			|| ft_strcmp(tokens[i], ">") == 0
			|| ft_strcmp(tokens[i], ">>") == 0)
		{
			if (!tokens[i + 1])
			{
				fprintf(stderr, "minishell: syntax error: missing filename\n");
				return (free_redirs(pending), free_command(head), NULL);
			}
			if (ft_strcmp(tokens[i], "<") == 0)
				type = OP_IN;
			else if (ft_strcmp(tokens[i], ">") == 0)
				type = OP_OUT;
			else
				type = OP_APPEND;
			r = new_redir(type, tokens[i + 1]);
			if (!r)
				return (free_redirs(pending), free_command(head), NULL);
			append_redir(&pending, r);
			i += 2;
		}
		else
		{
			argv[argc++] = tokens[i];
			i++;
		}
	}
	if (argc > 0)
	{
		new_cmd = finalize_cmd(argv, argc, pending, cur);
		if (!new_cmd)
			return (free_redirs(pending), free_command(head), NULL);
		if (!head)
			head = new_cmd;
	}
	else if (pending)
		free_redirs(pending);
	return (head);
}

static t_command	*parse_line(const char *line)
{
	char		**tokens;
	t_command	*cmds;
	int			i;

	tokens = tokenize(line);
	if (!tokens)
		return (NULL);
	if (!tokens[0])
	{
		free(tokens);
		return (NULL);
	}
	cmds = build_commands(tokens);
	i = 0;
	while (tokens[i])
	{
		free(tokens[i]);
		i++;
	}
	free(tokens);
	return (cmds);
}

int	main(int ac, char **av, char **envp)
{
	t_shell		shell;
	t_env		*env;
	t_command	*cmds;
	char		*line;

	(void)ac;
	(void)av;
	env = NULL;
	cmds = NULL;
	line = NULL;
	env = convert_tab_to_list(envp);
	if (!env)
		return (fprintf(stderr, "minishell: failed to load env\n"), 1);
	shell.env = &env;
	shell.last_status = 0;
	signals_setup_mode_prompt();
	while (1)
	{
		g_signal = 0;
		line = readline("minishell$ ");
		if (!line)
		{
			write(1, "exit\n", 5);
			break ;
		}
		if (*line == '\0')
		{
			free(line);
			continue ;
		}
		add_history(line);
		cmds = parse_line(line);
		free(line);
		line = NULL;
		if (cmds)
		{
			program_principal(cmds, &shell);
			fprintf(stderr, "exit code: %d\n", shell.last_status);
			free_command(cmds);
			cmds = NULL;
		}
	}
	free_env(env);
	return (shell.last_status);
}
