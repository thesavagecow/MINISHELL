#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

///////////////////////////////////////////////////////
// CHANGER TOUS LES PRINTF EN WRITE
// BIEN GERER TOUS LES CAS ERREURS : MESSAGES RETOURS, ECHO $?
        // ATTENTION cd : peut prendre seulement le chemin relatif ou absolu
        // cd ne marche pas pour l'instant, il se lance 
         // dans un process enfant, il faudra le tester dans le minishell voir aussi cd - cd .. etc
//////////////////////////////////////////////////////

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

int builtin_pwd(char **argv)
{
    char current_doss[1024];

    if ((argv[2] != NULL && ft_strcmp(argv[2], "--") == 0) && getcwd(current_doss, sizeof(current_doss)))
        return (printf("%s\n", current_doss), 0);
    if (argv[2] != NULL && argv[2][0] == '-')
        return (printf("minishell: %s: %c%c: invalid option\n", argv[1], argv[2][0], argv[2][1]), 1);
    else if (getcwd(current_doss, sizeof(current_doss)))
        return (printf("%s\n", current_doss), 0);
    else
        return (0);
}

char **copy_envp(char **envp)
{
    int i; 
    int j;
    int len;
    char **env;

    len = 0;
    while (envp[len])
        len++;
    i = 0;
    env = malloc(sizeof(char *) * (len + 1));
    if (!env)
        return (NULL);
    while (envp[i])
    {
        env[i] = malloc(ft_strlen(envp[i]) + 1);
        if (!env[i])
            return (NULL);
        j = 0;
        while (envp[i][j])
        {
            env[i][j] = envp[i][j];
            j++;
        }
        env[i][j] = '\0';
        i++;
    }
    env[i] = NULL;
    return (env);
}

void free_env(char **env)
{
    int i; 

    i = 0; 
    while (env[i])
    {
        free(env[i]);
        i++;
    }
    free(env);
}

char **sort_env(char **env)
{
    int i;
    int j;
    char *temp;

    i = 0;
    while (env[i])
    {
        j = i + 1;
        while (env[j])
        {
            if (ft_strcmp(env[i], env[j]) > 0)
            {
                temp = env[i];
                env[i] = env[j];
                env[j] = temp;
            }
            j++;
        }
        i++;
    }
    return (env);
}

void print_export(char **env)
{
    int i;

    i = 0;
    while (env[i])
    {
        printf("export %s\n", env[i]);
        i++;
    }
}

void add_export(char **argv, char **envp)
{

}

int builtin_export(char **argv, char **envp)
{
    char **env;

    env = copy_envp(envp);
    if (!env)
        return (1);
    if (!argv[2]) // 1 pour minishell
    {
        sort_env(env);
        print_export(env);
    }
    else
        add_export(argv, envp);
    free_env(env);
    return (0);
}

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
    if (ft_strcmp(argv[1], "export") == 0)
        return (builtin_export(argv, envp));
    else 
        return (0);
}


/*

int builtin_unset(char **argv)
{
	
}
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

int builtin_exit(char **argv)
{
	
}

{
}
*/