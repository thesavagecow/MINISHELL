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

///////////////////////////////////////////////////////////////////////////////
// GESTION DES ERREURS DE REDIRECTIONS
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

    redir = get_redir_index(cmd, err->io.redir_index);
    if (err->type == REDIR_ERR_IO)
    {
        fprintf(stderr, "minishell: %s: %s\n", 
            redir->u_data.target,
            strerror(err->io.err_no));
    }
    else if (err->type == REDIR_ERR_AMBIGOUS)
    {
        fprintf(stderr, "minishell: %s: ambigous redirect\n", 
        redir->u_data.target);
    }
}

///////////////////////////////////////////////////////////////////////////////
// GESTION DES ERREURS D'EXECUTION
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

    err_cmd = get_exec_index(cmd, err->cmd_index);
    if (err->type == EXEC_ERR_CMD_NOT_FOUND)
    {
        fprintf(stderr, "minishell: %s: %s\n", 
            err_cmd->argv[0],
            strerror(err->err_no));
    }
}