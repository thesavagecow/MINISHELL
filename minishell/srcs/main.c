/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlabrous <jlabrous@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/27 00:56:36 by jlabrous          #+#    #+#             */
/*   Updated: 2026/02/27 00:56:37 by jlabrous         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <readline/readline.h>
#include <readline/history.h>
#include <stdlib.h>
#include <string.h>

int	main(void)
{
	char	*line;
	int		status;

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
}

/* cc src/read.c -lreadline -o minishell */