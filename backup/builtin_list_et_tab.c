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

////////////////////////////////////////////////////////////////////////////////////////////////////////////
// VERSION DE ENVP EN LISTE CHAINEE pour sortie export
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

////////////////////////////////////////////////////////////////////////////////////////////////////////////
// VERSION DE ENVP SANS LISTE CHAINEE
////////////////////////////////////////////////////////////////////////////////////////////////////////////


char **duplicate_envp(char **envp)
{
    int i; 
    int j;
    int len;
    char **copy_envp;

    len = 0;
    while (envp[len])
        len++;
    i = 0;
    copy_envp = malloc(sizeof(char *) * (len + 1));
    if (!copy_envp)
        return (NULL);
    while (envp[i])
    {
        copy_envp[i] = malloc(ft_strlen(envp[i]) + 1);
        if (!copy_envp[i])
            return (NULL);
        j = 0;
        while (envp[i][j])
        {
            copy_envp[i][j] = envp[i][j];
            j++;
        }
        copy_envp[i][j] = '\0';
        i++;
    }
    copy_envp[i] = NULL;
    return (copy_envp);
}

void free_env(char **copy_envp)
{
    int i; 

    i = 0; 
    while (copy_envp[i])
    {
        free(copy_envp[i]);
        i++;
    }
    free(copy_envp);
}

char **sort_env(char **copy_envp)
{
    int i;
    int j;
    char *temp;

    i = 0;
    while (copy_envp[i])
    {
        j = i + 1;
        while (copy_envp[j])
        {
            if (ft_strcmp(copy_envp[i], copy_envp[j]) > 0)
            {
                temp = copy_envp[i];
                copy_envp[i] = copy_envp[j];
                copy_envp[j] = temp;
            }
            j++;
        }
        i++;
    }
    return (copy_envp);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////

void print_export(char **copy_envp)
{
    int i;
    int j;

    i = 0;
    while (copy_envp[i])
    {
        printf("export ");
        j = 0;
        while (copy_envp[i][j] && copy_envp[i][j] != '=')
        {
            printf("%c", copy_envp[i][j]);
            j++;
        }
        if (copy_envp[i][j] == '=')
        {
            printf("=\"");
            j++;
            while (copy_envp[i][j])
            {
                printf("%c", copy_envp[i][j]);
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

int add_export(char **argv, char **copy_envp)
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
        // CAS 1 export VAR
        equal = ft_strchr(argv[i], '=');
        if (!equal)
        {
            name = argv[i];
            if (!verif_name(name))
                return (printf("minishell: export: `%s\': not a valid identifier\n", name), 1);
            else
            {
                // ajouter dans export a copy_envp s'il n'existe pas déjà
            }
        }
        else 
        {
            // CAS 2 export VAR=value
            // CAS 3 export VAR=
        }
        i++;
    }
    return (0);
}

int builtin_export(char **argv, char **envp)
{
    char **copy_envp;
    int retour;

    copy_envp = duplicate_envp(envp);
    if (!copy_envp)
        return (1);
    if (!argv[2] || ft_strcmp(argv[2], "--") == 0) // 1 pour minishell
    {
        sort_env(copy_envp);
        print_export(copy_envp);
    }
    else
    {
        retour = add_export(argv, copy_envp);
        free_env(copy_envp);
        return (retour);
    }
    free_env(copy_envp);
    return (0);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////
// ENV
////////////////////////////////////////////////////////////////////////////////////////////////////////////
int builtin_env(char **envp)
{
    int i;

	i = 0;
	while (envp[i])
	{
		printf("%s\n", envp[i]);
		i++;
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
// MAIN
////////////////////////////////////////////////////////////////////////////////////////////////////////////
int main(int ac, char **argv, char **envp)
{
    if (ac == 1)
        return (0);
    // gerer : command not found && no such file or directory && permission denied
    if (ft_strcmp(argv[1], "echo") == 0)
        return (builtin_echo(argv));
    // gerer : to many arguments 
    if (ft_strcmp(argv[1], "cd") == 0)
        return (builtin_cd(argv));
    if (ft_strcmp(argv[1], "pwd") == 0)
        return (builtin_pwd(argv));
    if (ft_strcmp(argv[1], "export") == 0) // pas fini d'implémenter
        return (builtin_export(argv, envp));
    if (ft_strcmp(argv[1], "env") == 0)
        return(builtin_env(envp));
    else 
        return (0);
}

/*

int builtin_exit(char **argv)
{
	
}
*/