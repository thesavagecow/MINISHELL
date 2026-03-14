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

////////////////////////////////////////////////////////////////////////////////
// LA LIBRAIRIE
////////////////////////////////////////////////////////////////////////////////
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <string.h>

typedef struct s_redir
{
	t_operator_type	type;
	union
	{
		char	*target;
		int		fd;
	}	u_data;
	struct s_redir	*next;
}	t_redir;

typedef struct s_command
{
	char				**argv;
	t_redir				*redirs;
	struct s_command	*next;
}	t_command;

typedef struct s_env
{
    char            *name;
    char            *value;
    struct s_env    *next;
} t_env;

// gestion des erreurs pour les redirections 
typedef enum e_syscall_kind
{
	SYSCALL_OPEN,
	SYSCALL_DUP2,
	SYSCALL_CLOSE,
	SYSCALL_PIPE
}	t_syscall_kind;

typedef enum e_redir_error_type
{
	REDIR_ERR_AMBIGUOUS,
	REDIR_ERR_IO,
	REDIR_ERR_NOMEM
}	t_redir_error_type;

typedef struct s_redir_error
{
	t_redir_error_type	type;
	union
	{
		int				redir_index;
		struct
		{
			int				redir_index;
			t_syscall_kind	syscall;
			int				err_no;
		} io;
		int				err_no;
	};
}	t_redir_error;

// gestion des erreurs pour l'éxécution
typedef enum e_exec_error_type
{
	EXEC_ERR_CMD_NOT_FOUND,
	EXEC_ERR_NO_SUCH_FILE,
	EXEC_ERR_PERMISSION,
	EXEC_ERR_IS_DIR,
	EXEC_ERR_SYS,
	EXEC_ERR_NOMEM
}	t_exec_error_type;

typedef struct s_exec_error
{
	t_exec_error_type	type;
	union
	{
		int				cmd_index;
		struct
		{
			int				cmd_index;
			t_syscall_kind	syscall;
			int				err_no;
		} sys;
		int				err_no;
	};
}	t_exec_error;

////////////////////////////////////////////////////////////////////////////////
// LES OUTILS
////////////////////////////////////////////////////////////////////////////////
int ft_strlen(char *str)
{
    int len;

    len = 0;
    while (str[len])
        len++;
    return (len);
}

int ft_strcmp(const char *s1, const char *s2)
{
    int i;

    i = 0;
    while (((unsigned char *)s1)[i] && ((unsigned char *)s2)[i])
    {
        if (((unsigned char *)s1)[i] != ((unsigned char *)s2)[i])
            return (((unsigned char *)s1)[i] - ((unsigned char *)s2)[i]);
        i++;
    }
    return (((unsigned char *)s1)[i] - ((unsigned char *)s2)[i]);
}

char	*ft_strchr(char *str, char c)
{
	while (*str)
	{
		if (*str == c)
			return (str);
		str++;
	}
	if (c == '\0')
		return (str);
	return (NULL);
}

char *ft_strdup(char *src)
{
    int i;
    char *new;

    i = 0;
    new = NULL;
    if (!src)
        return (NULL);
    new = malloc(sizeof(char) * (ft_strlen(src) + 1));
    if (!new)
        return (NULL);
    while (src[i])
    {
        new[i] = src[i];
        i++;
    }
    new[i] = '\0';
    return (new);
}

char	*ft_strjoin(char *s1, char *s2)
{
	size_t	len;
	size_t	i;
	size_t	j;
	char	*str;

	i = 0;
	j = 0;
	if (!s1 || !s2)
		return (NULL);
	len = ft_strlen(s1) + ft_strlen(s2);
	str = malloc(sizeof(char) * (len + 1));
	if (!str)
		return (NULL);
	while (s1[i] != '\0')
	{
		str[i] = s1[i];
		i++;
	}
	while (s2[j] != '\0')
	{
		str[i + j] = s2[j];
		j++;
	}
	str[i + j] = '\0';
	return (str);
}

////////////////////////////////////////////////////////////////////////////////
// LES CLEANUP 
////////////////////////////////////////////////////////////////////////////////
void free_env(t_env *env)
{
    t_env *tmp;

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

    i = 0; 
    while (tab[i])
    {
        free(tab[i]);
        i++;
    }
    free(tab);
}

////////////////////////////////////////////////////////////////////////////////
// AFFICHAGE MESSAGE D'ERREURS DES REDIRECTIONS
////////////////////////////////////////////////////////////////////////////////
t_redir *get_redir_index(t_command *cmd, int index)
{
    t_redir *redir;
    int i;

    i = 0;
    redir = cmd->redir;
    while (redir)
    {
        if (i == index)
            return (redir); 
        redir = redir->next;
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

////////////////////////////////////////////////////////////////////////////////
// AFFICHAGE MESSAGE D'ERREURS D'EXECUTION
////////////////////////////////////////////////////////////////////////////////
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

////////////////////////////////////////////////////////////////////////////////
// TABLEAU ENVP EN LISTE CHAINEE ENV
////////////////////////////////////////////////////////////////////////////////
t_env *new_node(char *env_line)
{
    t_env *node;
    char *equal;

    node = malloc(sizeof(t_env));
    if (!node)
        return (NULL);
    equal = ft_strchr(env_line, '=');
    node->name = extract_name(env_line);
    if (equal)
        node->value = extract_value(env_line);
    else
        node->value = NULL;
    node->next = NULL;
    if (!node->name)
    {
        free(node);
        return (NULL);
    }
    return (node);
}

void add_back(t_env **env, t_env *new)
{
    t_env *last;

    if(!*env)
    {
        *env = new;
        return ;
    }
    last = *env;
    while (last->next)
        last = last->next;
    last->next = new;
}

t_env *convert_tab_to_list(char **envp)
{
    t_env *env;
    t_env *node;
    int i;

    i = 0;
    env = NULL;
    node = NULL;
    while (envp[i])
    {
        node = new_node(envp[i]);
        if (!node)
            return (free_env(env), NULL);
        add_back(&env, node);
        i++;
    }
    return (env);
}

////////////////////////////////////////////////////////////////////////////////
// LISTE CHAINEE ENV EN TABLEAU ENVP
////////////////////////////////////////////////////////////////////////////////
char **convert_list_to_tab(t_env *env)
{
    int i;
    t_env *len;
    char **tab;
    char *tmp;

    len = env;
    i = 0;
    while(len)
    {
        len = len->next;
        i++;
    }
    tab = malloc(sizeof(char *) * (i + 1));
    if (!tab)
        return (NULL);
    i = 0;
    while (env)
    {
        tab[i] = ft_strdup(env->name);
        if (!tab[i])
            return (free_tab(tab), NULL);
        tmp = tab[i];
        tab[i] = ft_strjoin(tmp, "=");
        free(tmp);
        if (!tab[i])
            return (free_tab(tab), NULL);
        if (env->value)
        {
            tmp = tab[i];
            tab[i] = ft_strjoin(tmp, env->value);
            free(tmp);
            if (!tab[i])
                return (free_tab(tab), NULL);
        }
        env = env->next;
        i++;
    }
    tab[i] = NULL;
    return (tab);
}

////////////////////////////////////////////////////////////////////////////////
// EXECUTION D'UNE COMMMANDE
////////////////////////////////////////////////////////////////////////////////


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
    {

    }
	if (errno == ENOENT || errno == ENOTDIR)
		return (perror(argv[0]), 127);
	if (errno == EACCES || errno == EISDIR || errno == ENOEXEC)
		return (perror(argv[0]), 126);
	return (perror(argv[0]), 1);
}

int	exec(t_command *cmd, t_env *env, int cmd_index, t_exec_error *err)
{
	if (cmd->argv && (!cmd->argv[0] || cmd->argv[0][0] == '\0'))
    {
        err->type = EXEC_ERR_CMD_NOT_FOUND;
        err->cmd_index = cmd_index;
        return (127);
    }
	if (ft_strchr(cmd->argv[0], '/'))
		return (exec_direct(cmd->argv[0], cmd->argv, env, cmd_index, err));
	return (exec_from_path(cmd->argv, env, cmd_index, err)):
}

///////////////////////////////////////////////////////////////////////////////
// LE MAIN
////////////////////////////////////////////////////////////////////////////////

int	main(int ac, char **av, char **envp)
{
	char	*line;
	int		status;
    t_env   *env;

    env = NULL;
    line = NULL;
    av = NULL;
    if (ac != 1)
        return (1); 
    env = convert_tab_to_list(envp);
    if (!env)
        return (1);
	status = 0; /* inutilise ici */
	while (1)
	{
		line = readline("minishell> ");
		if (line == NULL) /* Ctrl-D */
			return (status);
		if (strcmp(line, "exit") == 0)
			return (free(line), status);
		if (line[0] != '\0')
			add_history(line);
		free(line);
	}
    free_env(env);
}

/* cc src/read.c -lreadline -o minishell */