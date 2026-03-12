#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

/////////////////////////////////////////////////////////////////////////////////////////////////////////////
// GENERALE
////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////
// CHANGER TOUS LES PRINTF EN WRITE
// BIEN GERER TOUS LES CAS ERREURS : MESSAGES RETOURS, ECHO $?
////////////////////////////////////////////////////////////////////////////////////////////////////////////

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

////////////////////////////////////////////////////////////////////////////////////////////////////////////
// ECHO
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
// CD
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
// PWD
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
// EXPORT
////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////
// PAS OK POUR LA VARIABLE RETOUR TROUVER UNE AUTRE SOLUTION POUR FAIRE CA PARTOUT
// attention au test valgrind ./a.out export HO!LA=bonjour (voir dans minishell 
//si je dois faire le message moi meme (-bash: !LA=bonjour: event not found))
// voir si je fais le cas du VAR+= (ca ajoute à la valeur existente)
////////////////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct s_env
{
    char            *line;
    struct s_env    *next;

} t_env;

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

t_env *new_node(char *env_line)
{
    t_env *node;

    node = malloc(sizeof(t_env));
    if (!node)
        return (NULL);
    node->line = ft_strdup(env_line);
    if (!node->line)
        return (NULL);
    node->next = NULL;
    return (node);
}

void add_back(t_env **list, t_env *new)
{
    t_env *last;

    if(!*list)
    {
        *list = new;
        return ;
    }
    last = *list;
    while (last->next)
        last = last->next;
    last->next = new;
}

t_env *convert_tab_to_list(char **envp)
{
    t_env *list;
    int i;

    i = 0;
    list = NULL;
    while (envp[i])
    {
        add_back(&list, new_node(envp[i]));
        i++;
    }
    return (list);
}

char **convert_list_to_tab(t_env *list)
{
    int i;
    t_env *len;
    char **tab;

    len = list;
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
    while (list)
    {
        tab[i] = ft_strdup(list->line);
        if (!tab)
            return (free_env(tab), NULL);
        list = list->next;
        i++;
    }
    tab[i] = NULL;
    return (tab);
}

void free_list(t_env *list)
{
    t_env *tmp;

    while (list)
    {
        tmp = list->next;
        free(list->line)
        free(list);
        list = tmp;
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

////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////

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

char *extract_name(char *arg)
{
    int i;
    char *name;

    i = 0;
    name = NULL;
    if (!ft_strchr(arg, "="))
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
    int i;
    int len;
    int pos_equal;
    char *value;

    i = 0;
    while (arg[i] != '=')
        i++;
    pos_equal = i;
    len = 0;
    while (arg[i])
    {
        len++;
        i++;
    }
    value = malloc(sizeof(char) * (len + 1));
    if (!value)
        return (NULL);
    i = 0;
    while (arg[pos_equal])
    {
        value[i] = arg[pos_equal];
        pos_equal++;
        i++;
    }
    value[i] = '\0';
    return (value);
}

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t			i;
	unsigned char	*str1;
	unsigned char	*str2;

	i = 0;
	str1 = (unsigned char *)s1;
	str2 = (unsigned char *)s2;
	while (i < n && (str1[i] != '\0' && str2[i] != '\0'))
	{
		if (str1[i] != str2[i])
			return (str1[i] - str2[i]);
		i++;
	}
	if (i == n)
		return (0);
	return (str1[i] - str2[i]);
}

int verif_name_in_env(t_env *env, char *name)
{
    int len;

    len = ft_strlen(name);
    while(env)
    {
        if (ft_strncmp(env->line, name, len) == 0 && (env->line[len] == '=' || env->line[len] == '\0'))
            return (1);
        env = env->next;
    }
    return (0);
}

void add_line(t_env *env, char *name, char *value, char *equal)
{
    if (!equal)
        add_back(&env, new_node(name));
    else
    {
        if (equal && equal++ == '\0')
        {
            
        }

    }

}

int add_export(char **argv, t_env *env) // changer le nom de la fonction
{
    int i;
    char *name;
    char *value;
    char *equal;

    name = NULL;
    value = NULL;
    i = 2;
    //if (argv[2][0] == '-' && (is_letter(argv[2][1]) || argv[2][1] == '-')) // 1 dans minishell
        //return (printf("minishell: %s: %c%c: invalid option\n", argv[1], argv[2][0], argv[2][1]), 2);
    while (argv[i])
    {
        equal = ft_strchr(argv[i], '=');
        if (!equal) // cas 1 (ex : export HELLO)
        {
            name = argv[i];
            if (!verif_name(name))
                return (printf("minishell: export: `%s\': not a valid identifier\n", name), free(name), 1);
            if (!verif_name_in_env(env, name))
                return (add_line(env, name, NULL, equal), free(name), 0);
            return (free(name), 0); // je ne fais rien s'il existe déjà ?
        }
        else 
        {
            name = extract_name(argv[i]);
            if (!name)
                return (1);
            if (!arg_with_value)
            {
                value = NULL;
                if (!verif_name(name))
                    return (printf("minishell: export: `%s\': not a valid identifier\n", name), free(name), 1);
                if (!verif_name_in_env(env, name))
                    return (add_line(env, name, NULL, equal), free(name), 0);
                return (replace_value_env(env, name, NULL), free(name), 0);
            }
            value = extract_value(argv[i]);
            if (!value)
                return (free(name), 1);
            if (!verif_name(name))
                    return (printf("minishell: export: `%s\': not a valid identifier\n", name), free(name), free(value), 1);
                if (!verif_name_in_env(env, name))
                    return (add_line(env, name, value, equal), free(name), free(value), 0);
                return (replace_value_env(env, name, value), free(name), free(value), 0);
        }
        i++;
    }
    return (0);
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
        return (sort_env(tab_env), print_export(tab_env), free_tab(tab_env), 0);
    }
    retour = add_export(argv, env);
    return (retour);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
// ENV
// attention env n'affiche que des variables avec des valeurs.
////////////////////////////////////////////////////////////////////////////////////////////////////////////
int builtin_env(t_env *env)
{
	while (env)
	{
        if (env->line)
		    printf("%s\n", env->line);
		env = env->next;
	}
	return (0);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
// UNSET
////////////////////////////////////////////////////////////////////////////////////////////////////////////

/* int builtin_unset(char **argv)
{

} */


////////////////////////////////////////////////////////////////////////////////////////////////////////////
// EXIT
////////////////////////////////////////////////////////////////////////////////////////////////////////////

/*
int builtin_exit(char **argv)
{
	
}
*/

////////////////////////////////////////////////////////////////////////////////////////////////////////////
// MAIN
////////////////////////////////////////////////////////////////////////////////////////////////////////////
int main(int ac, char **argv, char **envp)
{
    t_env *env;

    env = NULL;
    if (ac == 1)
        return (1);
    env = convert_tab_to_list(envp);
    if (!env)
        return (1);
    // gerer : command not found && no such file or directory && permission denied
    if (ft_strcmp(argv[1], "echo") == 0)
        return (builtin_echo(argv));
    // gerer : to many arguments 
    if (ft_strcmp(argv[1], "cd") == 0)
        return (builtin_cd(argv));
    if (ft_strcmp(argv[1], "pwd") == 0)
        return (builtin_pwd(argv));
    if (ft_strcmp(argv[1], "export") == 0) // pas fini d'implémenter
        return (builtin_export(argv, env));
    if (ft_strcmp(argv[1], "env") == 0)
        return(builtin_env(envp, env));
    free_list(env);
    return (0);
}
