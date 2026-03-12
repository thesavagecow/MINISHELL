
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

int ft_strlen(char *str)
{
    int len;

    len = 0;
    while (str[len])
        len++;
    return (len);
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

int test_len(char *arg)
{
	int len;
	char *pos_equal;

	pos_equal = ft_strchr(arg, '=');
	if (!pos_equal)
		return (0);
	pos_equal++;
	len = ft_strlen(pos_equal);
	return (len);
}



int main(int ac, char **av)
{
	if (ac != 2)
		return (1);
	char *name = extract_name(av[1]);
	if (!name)
		return (1);
	char *value = extract_value(av[1]);
	if (!value)
		return (free(name), 1);
	printf("%s\n%s\n", name, value);
	int len = test_len(av[1]);
	printf("longueur de value :%d\n", len);
	return (free(name), free(value), 0);
}
