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
#include <stdbool.h>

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
    bool            exported;
    struct s_env    *next;
} t_env;

// gestion des erreurs pour les redirections 
typedef enum e_syscall_kind
{
	SYSCALL_OPEN,
	SYSCALL_DUP2,
	SYSCALL_CLOSE, //enlever ?
	SYSCALL_PIPE, //enlever ?
    SYSCALL_EXECVE,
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


// ma structure d'execution

typedef struct s_shell
{

    t_env **env;
    int last_exit_code;
} t_shell ;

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
// INITIALISATION DES STRUCTURES D'ERREUR
////////////////////////////////////////////////////////////////////////////////

void init_err_exec(t_exec_error *err_exec)
{
    err_exec->type = EXEC_ERR_NOMEM;
    err_exec->cmd_index = 0;
    err_exec->err_no = 0;
    err_exec->sys.cmd_index = 0;
    err_exec->sys.syscall = SYSCALL_OPEN;
    err_exec->sys.err_no = 0;
}

void init_err_redir(t_redir_error *err_redir)
{
    err_redir->type = REDIR_ERR_NOMEM;
    err_redir->io.redir_index = 0;
    err_redir->io.syscall = SYSCALL_OPEN;
    err_redir->io.err_no = 0;
    err_redir->err_no = 0;
}

////////////////////////////////////////////////////////////////////////////////
// LES CLEANUP 
////////////////////////////////////////////////////////////////////////////////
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

////////////////////////////////////////////////////////////////////////////////
// AFFICHAGE MESSAGE D'ERREURS DES REDIRECTIONS
////////////////////////////////////////////////////////////////////////////////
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
char *extract_name(char *arg)
{
    int i;
    char *name;

    i = 0;
    name = NULL;
    if (!ft_strchr(arg, '='))
    {
        name = ft_strdup(arg);
        if (!name)
            return (NULL);
        return (name);
    }
    while (arg[i] != '=')
        i++;
    name = malloc(sizeof(char) * (i + 1));
    if (!name)
        return (NULL);
    i = 0; 
    while (arg[i] != '=')
    {
        name[i] = arg[i];
        i++;
    }
    name[i] = '\0';
    return (name);
}

char *extract_value(char *arg)
{
    char *value;
    while (*arg != '=')
        arg++;
    arg++;
    value = ft_strdup(arg);
    if (!value)
        return (NULL);
    return (value);
}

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
    node->exported = true;
    node->next = NULL;
    if (!node->name)
        return (free(node), NULL);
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
        if (len->exported == true && len->value)
            i++;
        len = len->next;
    }
    tab = malloc(sizeof(char *) * (i + 1));
    if (!tab)
        return (NULL);
    i = 0;
    while (env)
    {
        if (env->exported == true && env->value)
        {
            tab[i] = ft_strdup(env->name);
            if (!tab[i])
                return (free_tab(tab), NULL);
            tmp = tab[i];
            tab[i] = ft_strjoin(tmp, "=");
            free(tmp);
            if (!tab[i])
                return (free_tab(tab), NULL);
            tmp = tab[i];
            tab[i] = ft_strjoin(tmp, env->value);
            free(tmp);
            if (!tab[i])
                return (free_tab(tab), NULL);
            i++;
        }
        env = env->next;
    }
    tab[i] = NULL;
    return (tab);
}

////////////////////////////////////////////////////////////////////////////////
// DECOUPER LE PATH
////////////////////////////////////////////////////////////////////////////////
static size_t	count_parts(const char *s)
{
	size_t	i;
	size_t	count;

	i = 0;
	count = 1;
	while (s[i] != '\0')
	{
		if (s[i] == ':')
			count++;
		i++;
	}
	return (count);
}

static char	*dup_part(const char *s, size_t start, size_t end)
{
	char	*part;
	size_t	i;
	size_t	len;

	len = end - start;
	if (len == 0)
		len = 1;
	part = (char *)malloc(len + 1);
	if (!part)
		return (NULL);
	if (end == start)
		part[0] = '.';
	else
	{
		i = 0;
		while (start + i < end)
		{
			part[i] = s[start + i];
			i++;
		}
	}
	part[len] = '\0';
	return (part);
}

static int	fill_parts(char **tab, const char *s)
{
	size_t	i;
	size_t	j;
	size_t	start;

	i = 0;
	j = 0;
	start = 0;
	while (s[i] != '\0')
	{
		if (s[i] == ':')
		{
			tab[j] = dup_part(s, start, i);
			if (!tab[j])
				return (0);
			j++;
			start = i + 1;
		}
		i++;
	}
	tab[j] = dup_part(s, start, i);
	if (!tab[j])
		return (0);
	tab[j + 1] = NULL;
	return (1);
}

char	**split_path(const char *s)
{
	char	**tab;
	size_t	i;
	size_t	parts;

	if (!s || s[0] == '\0')
		return (NULL);
	parts = count_parts(s);
	tab = (char **)malloc(sizeof(char *) * (parts + 1));
	if (!tab)
		return (NULL);
	i = 0;
	while (i < parts + 1)
		tab[i++] = NULL;
	if (!fill_parts(tab, s))
		return (free_tab(tab), NULL);
	return (tab);
}

////////////////////////////////////////////////////////////////////////////////
// TROUVER LE CHEMIN D'UNE COMMANDE
////////////////////////////////////////////////////////////////////////////////
char	**get_paths(char *const envp[])
{
	int		i;
	char	*value;

	i = 0;
	while (envp && envp[i])
	{
		if (envp[i][0] == 'P' && envp[i][1] == 'A'
			&& envp[i][2] == 'T' && envp[i][3] == 'H'
			&& envp[i][4] == '=')
		{
			value = envp[i] + 5;
			if (*value == '\0')
				return (NULL);
			return (split_path(value));
		}
		i++;
	}
	return (NULL);
}

char	*join_path(const char *dir, const char *cmd)
{
	size_t	i;
	size_t	j;
	size_t	dir_len;
	size_t	cmd_len;
	char	*path;

	if (!dir || !cmd)
		return (NULL);
	dir_len = ft_strlen(dir);
	cmd_len = ft_strlen(cmd);
	path = malloc(dir_len + cmd_len + 2);
	if (!path)
		return (NULL);
	i = 0;
	while (i < dir_len)
	{
		path[i] = dir[i];
		i++;
	}
	path[i++] = '/';
	j = 0;
	while (j < cmd_len)
		path[i++] = cmd[j++];
	path[i] = '\0';
	return (path);
}

////////////////////////////////////////////////////////////////////////////////
// EXECUTION D'UNE COMMMANDE
////////////////////////////////////////////////////////////////////////////////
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


////////////////////////////////////////////////////////////////////////////////
// LES REDIRECTIONS
////////////////////////////////////////////////////////////////////////////////
int	redirections(t_redir *redirs, t_redir_error *err_redir)
{
	int		fd;
    int     index;
	char	*file;

    index = 0;
	while (redirs)
	{
		file = redirs->u_data.target;
		if (redirs->type == OP_IN)
		{
			fd = open(file, O_RDONLY);
			if (fd < 0)
            {
                err_redir->type = REDIR_ERR_IO;
                err_redir->io.redir_index = index;
                err_redir->io.syscall = SYSCALL_OPEN;
                err_redir->io.err_no = errno;
                return (1);
            }
			if (dup2(fd, STDIN_FILENO) < 0)
            {
                close(fd);
                err_redir->type = REDIR_ERR_IO;
                err_redir->io.redir_index = index;
                err_redir->io.syscall = SYSCALL_DUP2;
                err_redir->io.err_no = errno;
                return (1);
            }
			close(fd);
		}
		else if (redirs->type == OP_OUT)
		{
			fd = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
			if (fd < 0)
            {
                err_redir->type = REDIR_ERR_IO;
                err_redir->io.redir_index = index;
                err_redir->io.syscall = SYSCALL_OPEN;
                err_redir->io.err_no = errno;
                return (1);
            }
			if (dup2(fd, STDOUT_FILENO) < 0)
            {
                close(fd);
                err_redir->type = REDIR_ERR_IO;
                err_redir->io.redir_index = index;
                err_redir->io.syscall = SYSCALL_DUP2;
                err_redir->io.err_no = errno;
                return (1);
            }
			close(fd);
		}
		else if (redirs->type == OP_APPEND)
		{
			fd = open(file, O_WRONLY | O_CREAT | O_APPEND, 0644);
			if (fd < 0)
            {
                err_redir->type = REDIR_ERR_IO;
                err_redir->io.redir_index = index;
                err_redir->io.syscall = SYSCALL_OPEN;
                err_redir->io.err_no = errno;
                return (1);
            }
			if (dup2(fd, STDOUT_FILENO) < 0)
            {
                close(fd);
                err_redir->type = REDIR_ERR_IO;
                err_redir->io.redir_index = index;
                err_redir->io.syscall = SYSCALL_DUP2;
                err_redir->io.err_no = errno;
                return (1);
            }
			close(fd);
		}
		else if (redirs->type == OP_HEREDOC)
		{
			if (dup2(redirs->u_data.fd, STDIN_FILENO) < 0)
            {
                close(redirs->u_data.fd);
                err_redir->type = REDIR_ERR_IO;
                err_redir->io.redir_index = index;
                err_redir->io.syscall = SYSCALL_DUP2;
                err_redir->io.err_no = errno;
                return (1);
            }
			close(redirs->u_data.fd);
		}
		redirs = redirs->next;
        index++;
	}
    return (0);
}

////////////////////////////////////////////////////////////////////////////////
// LES BUILTINS
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// EXPORT
////////////////////////////////////////////////////////////////////////////////
// converti la list envp en tab mais avec les var sans valeur qui sont exportées. 
char **convert_list_export(t_env *env)
{
    int i;
    t_env *len;
    char **tab;
    char *tmp;

    len = env;
    i = 0;
    tmp = NULL;
    while(len)
    {
        if (len->exported == true)
            i++;
        len = len->next;
    }
    tab = malloc(sizeof(char *) * (i + 1));
    if (!tab)
        return (NULL);
    i = 0;
    while (env)
    {
        if (env->exported == true)
        {
            tab[i] = ft_strdup(env->name);
            if (!tab[i])
                return (free_tab(tab), NULL);
            if (env->value)
            {
                tmp = tab[i];
                tab[i] = ft_strjoin(tmp, "=");
                free(tmp);
                if (!tab[i])
                    return (free_tab(tab), NULL);
                tmp = tab[i];
                tab[i] = ft_strjoin(tmp, env->value);
                free(tmp);
                if (!tab[i])
                    return (free_tab(tab), NULL);
            }
            i++;
        }
        env = env->next;
    }
    tab[i] = NULL;
    return (tab);
}

// pour 'export' = trie du tableau et print de chaque ligne du tableau
char **sort_tab(char **tab)
{
    int i;
    int j;
    char *temp;

    i = 0;
    while (tab[i])
    {
        j = i + 1;
        while (tab[j])
        {
            if (ft_strcmp(tab[i], tab[j]) > 0)
            {
                temp = tab[i];
                tab[i] = tab[j];
                tab[j] = temp;
            }
            j++;
        }
        i++;
    }
    return (tab);
}

void print_export(char **tab)
{
    int i;
    int j;

    i = 0;
    while (tab[i])
    {
        printf("export ");
        j = 0;
        while (tab[i][j] && tab[i][j] != '=')
        {
            printf("%c", tab[i][j]);
            j++;
        }
        if (tab[i][j] == '=')
        {
            printf("=\"");
            j++;
            while (tab[i][j])
            {
                printf("%c", tab[i][j]);
                j++;
            }
            printf("\"");
        }
        printf("\n");
        i++;
    }
}

//vérification du bon format de NAME
int is_letter(char a)
{
    if ((a >= 'A' && a <= 'Z') || (a >= 'a' && a <= 'z'))
        return (1);
    return (0);
}

int is_nb(char nb)
{
    if (nb >= '0' && nb <= '9')
        return (1);
    return (0);
}

int verif_name(char *arg)
{
    int i;

    i = 0;
    if (!arg || arg[0] == '\0')
        return (0);
    if (arg[0] != '_' && !is_letter(arg[0]))
            return (0);
    while (arg[i])
    {
        if (arg[i] != '_' && !is_letter(arg[i]) && !is_nb(arg[i]) )
            return (0);
        i++;
    }
    return (1);
}

int verif_name_in_env(t_env *env, char *name)
{
    while(env)
    {
        if (ft_strcmp(env->name, name) == 0)
            return (1);
        env = env->next;
    }
    return (0);
}

// modification de la liste 'env' (ajout d'une variable)
void add_line(t_env *env, char *name, char *value, char *equal)
{
    t_env *new; 
    t_env *tmp;

    new = malloc(sizeof(t_env));
    if (!new)
        return ;
    new->name = ft_strdup(name);
    if (!new->name)
        return (free(new));
    if (value)
    {
        new->value = ft_strdup(value);
        if (!new->value)
            return (free(new->name), free(new));
    }
    else
    {
        if (equal)
        {
            new->value = ft_strdup("");
            if(!new->value)
            {
                free(new->name);
                free(new);
                return ;
            }
        }
        else 
            new->value = NULL;
    }
    new->exported = true;
    new->next = NULL;
    tmp = env;
    while (tmp->next)
        tmp = tmp->next;
    tmp->next = new;
}

void replace_value_env(t_env *env, char *name, char *value)
{
    while (env)
    {
        if (ft_strcmp(env->name, name) == 0)
        {
            free(env->value);
            if (value)
            {
                env->value = ft_strdup(value);
                if (!env->value)
                    return ;
            }
            else
                env->value = NULL;
            return ;
        }
        env = env->next;
    }
}

void set_exported(t_env *env, char *name)
{
    while (env)
    {
        if (ft_strcmp(env->name, name) == 0)
        {
            env->exported = true;
            return ;
        }
        env = env->next;
    }
}

int add_export(char **argv, t_env *env)
{
    char *name; 
    char *value; 
    char *equal;
    int i; 
    int retour;

    name = NULL;
    value = NULL;
    i = 1;
    retour = 0;
    while (argv[i])
    {
        equal = ft_strchr(argv[i], '=');
        if (!equal) // CAS 1 (ex: export HELLO)
        {
            name = argv[i];
            if (!verif_name(name))
            {
                printf("minishell: export: `%s': not a valid identifier\n", name);
                retour = 1;
                i++;
                continue ;
            }
            if (!verif_name_in_env(env, name))
                add_line(env, name, NULL, equal);
            else 
                set_exported(env, name);
        }
        else // CAS 2 ET 3
        {
            name = extract_name(argv[i]);
            if (!name)
                return (1);
            if (!verif_name(name))
            {
                printf("minishell: export: `%s': not a valid identifier\n", argv[i]);
                free(name);
                retour = 1;
                i++;
                continue ;
            }
            value = extract_value(argv[i]);
            if (!value)
                return (free(name), 1);
            if (value[0] == '\0') 
            {
                if (!verif_name_in_env(env, name))
                    add_line(env, name, "", equal);
                else
                {
                    replace_value_env(env, name, "");
                    set_exported(env, name);
                }
            }
            else 
            {
                if (!verif_name_in_env(env, name))
                    add_line(env, name, value, equal);
                else
                {
                    replace_value_env(env, name, value);
                    set_exported(env, name);
                }
            }
            free(name); 
            free(value);
        }
        i++;
    }
    return (retour);
}

int builtin_export(char **argv, t_env **env)
{
    char **tab_env;
    int retour;

    tab_env = NULL;
    if (!argv[1] || ft_strcmp(argv[1], "--") == 0)
    {
        tab_env = convert_list_export(*env);
        if (!tab_env)
            return (1);
        return (sort_tab(tab_env), print_export(tab_env), free_tab(tab_env), 0);
    }
    retour = add_export(argv, *env);
    return (retour);
}

////////////////////////////////////////////////////////////////////////////////
// UNSET
////////////////////////////////////////////////////////////////////////////////
void remove_node(t_env **env, char *name)
{
    t_env *curr;
    t_env *prev;

    curr = *env;
    prev = NULL;
    while (curr)
    {
        if (ft_strcmp(curr->name, name) == 0)
        {
            if (prev)
                prev->next = curr->next;
            else 
                *env = curr->next;
            free(curr->name);
            free(curr->value);
            free(curr);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

int builtin_unset(char **argv, t_env **env)
{
    int retour;
    int i;
    char *name;
    char *equal;

    i = 1;
    name = NULL;
    equal = NULL;
    retour = 0;
    while (argv[i])
    {
        equal = ft_strchr(argv[i], '=');
        if (equal)
        {
            name = extract_name(argv[i]);
            if (!name)
                return (1);
        }
        else
            name = argv[i];
        if (!verif_name(name))
        {
            printf("minishell: unset: `%s': not a valid identifier\n", argv[i]);
            retour = 1;
        }
        else 
        {
            if (verif_name_in_env(*env, name))
                remove_node(env, name);
        }
        if (equal)
            free(name);
        i++;
    }
    return (retour);
}

////////////////////////////////////////////////////////////////////////////////
// ECHO
////////////////////////////////////////////////////////////////////////////////
int option_n(char *option)
{
    int i;

    if (option[0] != '-')
        return (0);
    i = 1;
    if (option[i] == '\0')
        return (0);
    while (option[i] == 'n') 
        i++;
    if (option[i] == '\0')
        return (1);
    return (0);
}

int builtin_echo(char **argv)
{
	int i;
    int newline;

	i = 1;
    newline = 1;
    while (argv[i] && option_n(argv[i]))
    {
        newline = 0;
        i++;
    }
    while(argv[i])
	{
		printf("%s", argv[i]);
		if (argv[i + 1])
			printf(" ");
		i++;
	}
    if (newline)
	    printf("\n");
	return (0);
}

////////////////////////////////////////////////////////////////////////////////
// CD
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
// ATTENTION peut prendre seulement le chemin relatif ou absolu
// cd ne marche pas pour l'instant, il se lance 
// dans un process enfant, il faudra le tester dans le minishell voir aussi cd - cd .. etc
/////////////////////////////////////////////////////////////////////////////////
t_env *new_env_node(char *name, char *value)
{
    t_env *new_node;

    new_node = malloc(sizeof(t_env));
    if (!new_node)
        return (NULL);
    new_node->name = ft_strdup(name);
    if (!new_node->name)
        return (free(new_node), NULL);
    if (value)
    {
        new_node->value = ft_strdup(value);
        if (!new_node->value)
        {
            free(new_node->name);
            free(new_node);
            return (NULL);
        }
    }
    else 
        new_node->value = NULL;
    new_node->exported = true;
    new_node->next = NULL;
    return (new_node);
}

char *get_env_value(t_env *env, char *str)
{
    while (env)
    {
        if (ft_strcmp(env->name, str) == 0)
            return (env->value);
        env = env->next;
    }
    return (NULL);
}

int builtin_cd(char **argv, t_env **env)
{
    char cwd[1024];
	char *dossier;

    dossier = NULL;
    if (argv[2])
        return (printf("minishell: cd: too many arguments\n"), 1);
    if (!getcwd(cwd, sizeof(cwd)))
        return (printf("minishell: cd: error getting current directory\n"), 1);
    if (!argv[1])
    {
        dossier = get_env_value(*env, "HOME");
        if (!dossier)
            return (printf("minishell: cd: HOME not set\n"), 1);
    }
    else if (ft_strcmp(argv[1], "-") == 0)
    {
        dossier = get_env_value(*env, "OLDPWD");
        if (!dossier)
            return (printf("minishell: cd: OLDPWD not set\n"), 1);
        printf("%s\n", dossier);
    }
    else
	    dossier = argv[1];
	if (chdir(dossier) != 0)
        return (printf("minishell: cd: %s: %s\n", dossier, strerror(errno)), 1);
    if (get_env_value(*env, "OLDPWD"))
        replace_value_env(*env, "OLDPWD", cwd);
    else
        add_back(env, new_env_node("OLDPWD", cwd));
    if (!getcwd(cwd, sizeof(cwd)))
        return (printf("minishell: cd: error getting new directory\n"), 1);
    if (get_env_value(*env, "PWD"))
        replace_value_env(*env, "PWD", cwd);
    else
        add_back(env, new_env_node("PWD", cwd));
    return (0);
}

////////////////////////////////////////////////////////////////////////////////
// PWD
////////////////////////////////////////////////////////////////////////////////
int builtin_pwd(char **argv)
{
    char current_doss[1024];

    if (argv[1] != NULL && (argv[1][0] == '-' && ft_strcmp(argv[1], "--") != 0))
    {
        if (argv[1][1])
            return (fprintf(stderr, "minishell: pwd: %c%c: invalid option\n", argv[1][0], 
            argv[1][1]), 2);
        else 
            return (fprintf(stderr, "minishell: pwd: %c: invalid option\n", argv[1][0]), 2);
    }
    if (!getcwd(current_doss, sizeof(current_doss)))
        return (perror("minishell: pwd"), 1);
    return (printf("%s\n", current_doss), 0);
}

////////////////////////////////////////////////////////////////////////////////
// ENV
////////////////////////////////////////////////////////////////////////////////
int builtin_env(char **argv, t_env *env)
{
    if (argv[1])
        return (printf("minishell: env: too many arguments\n"), 1);
    while (env)
    {
        if (env->exported == true && env->name && env->value)
            printf("%s=%s\n", env->name, env->value);
        env = env->next;
    }
    return (0);
}

////////////////////////////////////////////////////////////////////////////////
// EXIT
////////////////////////////////////////////////////////////////////////////////

int is_numeric(char *str)
{
    int i;

    i = 0;
    while (str[i] == ' ' || (str[i] >= '\t' && str[i] <= '\r'))
        i++;
    if (str[i] == '+' || str[i] == '-')
        i++;
    if (str[i] == '\0')
        return (0);
    while (str[i] >= '0' && str[i] <= '9')
        i++;
    if (str[i] == '\0')
        return (1);
    return (0);
}

int ft_atoi(const char *str)
{
    int res;
    int sign;
    int i;

    res = 0;
    i = 0;
    sign = 1;
    while (str[i] == ' ' || (str[i] >= '\t' && str[i] <= '\r'))
        i++;
    if (str[i] == '-' || str[i] == '+')
    {
        if (str[i] == '-')
            sign *= -1;
        i++;
    }
    while (str[i] >= '0' && str[i] <= '9')
    {
        res = res * 10 + (str[i] - '0');
        i++;
    }
    return (res * sign);
}

int builtin_exit(char **argv, t_shell *shell)
{
    int nb;

    nb = 0;
    if (argv[0] && !argv[1])
    {
        printf("exit\n");
        exit (shell->last_exit_code);
    }
    if (argv[1] && !is_numeric(argv[1]))
    {
        printf("exit\n");
        fprintf(stderr, "minishell: exit: %s: numeric argument required\n", argv[1]);
        exit(2);
    }
    if (argv[2])
    {
        printf("exit\n");
        fprintf(stderr, "minishell: exit: too many arguments\n");
        return (shell->last_exit_code);
    }
    nb = ft_atoi(argv[1]);
    printf("exit\n");
    exit ((unsigned char)nb);
}

////////////////////////////////////////////////////////////////////////////////
// EXECUTION D'UN BUILTIN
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

int execute_builtin(t_command *cmd, t_shell *shell)
{
	if (ft_strcmp(cmd->argv[0], "echo") == 0)
		return (builtin_echo(cmd->argv));
	if (ft_strcmp(cmd->argv[0], "cd") == 0)
		return (builtin_cd(cmd->argv, shell->env));
	if (ft_strcmp(cmd->argv[0], "pwd") == 0)
		return (builtin_pwd(cmd->argv));
	if (ft_strcmp(cmd->argv[0], "export") == 0)
		return (builtin_export(cmd->argv, shell->env));
	if (ft_strcmp(cmd->argv[0], "unset") == 0)
		return (builtin_unset(cmd->argv, shell->env));
	if (ft_strcmp(cmd->argv[0], "env") == 0)
		return (builtin_env(cmd->argv, *(shell->env)));
	if (ft_strcmp(cmd->argv[0], "exit") == 0)
		return (builtin_exit(cmd->argv, shell));
	return (1);
}

int exec_one_builtin_safety (t_command *cmd, t_shell *shell,
    t_redir_error *err_redir)
{
    int saved_stdout;
    int saved_stdin;
    int ret;

    if (cmd->redirs)
    {
        saved_stdout = dup(STDOUT_FILENO);
        saved_stdin  = dup(STDIN_FILENO);
        if (saved_stdout < 0)
            return (perror("minishell: dup"), 1);
        if (saved_stdin < 0)
            return (perror("minishell: dup"), close(saved_stdout), 1);
        if (redirections(cmd->redirs, err_redir))
        {
            print_redir_error(err_redir, cmd);
            close(saved_stdout);
            close(saved_stdin);
            return (1);
        }
        ret = execute_builtin(cmd, shell);
        dup2(saved_stdout, STDOUT_FILENO);
        dup2(saved_stdin, STDIN_FILENO);
        close(saved_stdout);
        close(saved_stdin);
        return (ret);
    }
    else
        return (execute_builtin(cmd, shell));
}

////////////////////////////////////////////////////////////////////////////////
// PROGRAMME PRINCIPAL
////////////////////////////////////////////////////////////////////////////////
void add_var_local(t_env **env, char *str)
{
    t_env *new;
    char *name;
    char *value;

    name = extract_name(str);
    new = NULL;
    if (!name)
        return ;
    value = extract_value(str);
    if (!value)
        return (free(name));
    // est-ce qye je fais la verif de name ? ou c'est dans le parsing ? retour bash
    // 'command not found'
    if (verif_name_in_env(*env, name))
        replace_value_env(*env, name, value);
    else
    {
        new = new_env_node(name, value);
        if (!new)
            return (free(name), free(value));
        new->exported = false;
        add_back(env, new);
    }
    free(name);
    free(value);
}

int wait_all_children_return_last(void)
{
    int status;
    int last_exit = 0;
    
    while (wait(&status) > 0)
    {
        if (WIFEXITED(status))
            last_exit = WEXITSTATUS(status);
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
	if (is_builtin(cmd->argv[0]))
		return (exec_one_builtin_safety(cmd, shell, &err_redir));
	pid = fork();
	if (pid < 0)
	{
		perror("minishell: fork");
		return (1);
	}
	if (pid == 0)
	{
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
    if (WIFEXITED(status))
	    return (WEXITSTATUS(status));
    // gestion des signaux
    return (1);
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

    index = 0;
    ret = 0;
    init_err_redir(&err_redir);
    init_err_exec(&err_exec);
    first_cmd = cmd;
	while (cmd)
	{
		if (cmd->next && pipe(pipefd) < 0)
        {
            perror("minishell: pipe");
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
			perror("fork");
			return (1);
		}
		if (pid == 0)
		{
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
			if (cmd->redirs && redirections (cmd->redirs, &err_redir))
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
	return (wait_all_children_return_last());
}

int program_principal(t_command *cmd, t_shell *shell)
{
	if (!cmd)
		return (0);
    if (cmd->argv && cmd->argv[0] &&
        ft_strchr(cmd->argv[0], '=') && !cmd->argv[1])
    {
        add_var_local(shell->env, cmd->argv[0]);
        return (shell->last_exit_code = 0);
    }
	if (!cmd->next)
        shell->last_exit_code = exec_one_cmd(cmd, shell);
    else 
        shell->last_exit_code = exec_multi_commands(cmd, shell);
	return (shell->last_exit_code);
}

////////////////////////////////////////////////////////////////////////////////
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
    if (!envp)
        default_envp(envp);
    env = convert_tab_to_list(envp);
    if (!env)
        return (1);
	status = 0; /* inutilise ici */
	while (1)
	{
		line = readline("minishell> ");
		if (line == NULL) /* Ctrl-D */
			return (status);
		if (ft_strcmp(line, "exit") == 0)
			return (free(line), status);
		if (line[0] != '\0')
			add_history(line);
		free(line);
	}
    free_tab(env);
}

/* cc src/read.c -lreadline -o minishell */