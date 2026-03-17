#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>


////////////////////////////////////////////////////////////////////////////////////////////////////////////
// LES STRUCTURES
////////////////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct s_env
{
    char            *name;
    char            *value;
    struct s_env    *next;
} t_env;

////////////////////////////////////////////////////////////////////////////////////////////////////////////
// OUTILS
////////////////////////////////////////////////////////////////////////////////////////////////////////////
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

////////////////////////////////////////////////////////////////////////////////////////////////////////////
// CLEANUP
////////////////////////////////////////////////////////////////////////////////////////////////////////////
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

////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////EXPORT////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////
// GESTION DE LA LISTE CHAINEE  > ENV <  EN TABLEAU
////////////////////////////////////////////////////////////////////////////////////////////////////////////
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

////////////////////////////////////////////////////////////////////////////////////////////////////////////
// EXTRACT NAME && VALUE
////////////////////////////////////////////////////////////////////////////////////////////////////////////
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

////////////////////////////////////////////////////////////////////////////////////////////////////////////
// GESTION DU TABLEAU  > ENVP < EN LISTE CHAINEE
////////////////////////////////////////////////////////////////////////////////////////////////////////////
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

////////////////////////////////////////////////////////////////////////////////////////////////////////////
// VERIFICATION DE NAME
////////////////////////////////////////////////////////////////////////////////////////////////////////////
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

////////////////////////////////////////////////////////////////////////////////////////////////////////////
// MODIFICATION DE LA LISTE CHAINEE ENV
////////////////////////////////////////////////////////////////////////////////////////////////////////////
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

////////////////////////////////////////////////////////////////////////////////////////////////////////////
// FONCTION PRINCIPALE
////////////////////////////////////////////////////////////////////////////////////////////////////////////
int add_export(char **argv, t_env *env)
{
    char *name; 
    char *value; 
    char *equal;
    int i; 
    int retour;

    name = NULL;
    value = NULL;
    i = 2;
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
            if (*value == '\0') 
            {
                if (!verif_name_in_env(env, name))
                    add_line(env, name, "", equal);
                else 
                    replace_value_env(env, name, "");
            }
            else 
            {
                if (!verif_name_in_env(env, name))
                    add_line(env, name, value, equal);
                else 
                    replace_value_env(env, name, value); 
            }
            free(name); 
            free(value);
        }
        i++;
    }
    return (retour);
}

int builtin_export(char **argv, t_env *env)
{
    char **tab_env;
    int retour;

    tab_env = NULL;
    if (!argv[2] || ft_strcmp(argv[2], "--") == 0) // 1 pour minishell
    {
        tab_env = convert_list_to_tab(env);
        if (!tab_env)
            return (1);
        return (sort_tab(tab_env), print_export(tab_env), free_tab(tab_env), 0);
    }
    retour = add_export(argv, env);
    return (retour);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////ENV///////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////

int builtin_env(char **argv, t_env *env)
{
    if (argv[1])
        return (printf("minishell: env: too many arguments\n"), 1);
    while (env)
    {
        if (env->name && env->value)
            printf("%s=%s\n", env->name, env->value);
        env = env->next;
    }
    return (0);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////UNSET/////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////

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

int builtin_unset(char **argv, t_env *env)
{
    int retour;
    int i;
    char *name;
    char *equal;

    i = 2;
    name = NULL;
    equal = NULL;
    retour = 0;
    while (argv[i])
    {
        equal = ft_strchr(argv[i], '=');
        if (!equal)
        {
            name = argv[i];
            if (!verif_name(name))
            {
                printf("minishell: unset: `%s': not a valid identifier\n", name);
                retour = 1;
                i++;
                continue ;
            }
            if (verif_name_in_env(env, name))
                remove_node(&env, name);
        }
        else 
        {
            name = extract_name(argv[i]);
            if (!name)
                return (1);
            if (!verif_name(name))
            {
                printf("minishell: unset: `%s': not a valid identifier\n", argv[i]);
                free(name);
                retour = 1;
                i++;
                continue ;
            }
            if (verif_name_in_env(env, name))
                remove_node(&env, name);
            free(name);
        }
        i++;
    }
    return (retour);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////EXIT//////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////




////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////ECHO//////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////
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

	i = 2; // dans le minishell c'est 1 pour le premier arg.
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

////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////CD////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////
// ATTENTION peut prendre seulement le chemin relatif ou absolu
// cd ne marche pas pour l'instant, il se lance 
// dans un process enfant, il faudra le tester dans le minishell voir aussi cd - cd .. etc
////////////////////////////////////////////////////////////////////////////////////////////////////////////
int builtin_cd(char **argv)
{
	char *dossier;

    if (argv[3])
        return (printf("minishell: cd: too many arguments\n"), 1);
    if (!argv[2]) // 1 dans minishell
    {
        dossier = getenv("HOME");
        if (!dossier)
            return (printf("minishell: cd: HOME not set\n"), 1);
    }
    else 
	    dossier = argv[2]; // 1 dans minishell
	if (chdir(dossier) != 0)
        return (perror("cd"), 1);
    return (0);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////PWD///////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////
int builtin_pwd(char **argv)
{
    char current_doss[1024];

    if ((argv[2] != NULL && ft_strcmp(argv[2], "--") == 0) && getcwd(current_doss, sizeof(current_doss)))
        return (printf("%s\n", current_doss), 0);
    if (argv[2] != NULL && argv[2][0] == '-')
        return (printf("minishell: %s: %c%c: invalid option\n", argv[1], argv[2][0], argv[2][1]), 2);
    if (getcwd(current_doss, sizeof(current_doss)))
        return (printf("%s\n", current_doss), 0);
    else
        return (0);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////MAIN//////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////
int main (int ac, char **argv, char **envp)
{
    t_env *env;
    int retour;

    env = NULL;
    if (ac <= 1)
        return (1);
    env = convert_tab_to_list(envp);
    if (!env)
        return (1);
    if (ft_strcmp(argv[1], "export") == 0)
    {
        retour = builtin_export(argv, env);
        return (free_env(env), retour);
    }
    if (ft_strcmp(argv[1], "env") == 0)
    {
        retour = builtin_env(env);
        return (free_env(env), retour);
    }
    if (ft_strcmp(argv[1], "unset") == 0)
    {
        retour = builtin_unset(argv, env);
        return (free_env(env), retour);
    }
    if (ft_strcmp(argv[1], "echo") == 0)
        builtin_echo(argv);
    if (ft_strcmp(argv[1], "cd") == 0)
    {
        retour = builtin_cd(argv);
        return (free_env(env), retour);
    }
    if (ft_strcmp(argv[1], "pwd") == 0)
    {
        retour = builtin_pwd(argv);
        return (free_env(env), retour);
    }
    /*if (ft_strcmp(argv[1], "exit") == 0)
    {
        retour = exit();
        return (free_env(env), retour);
    }*/
    free_env(env);
    return(0);
}