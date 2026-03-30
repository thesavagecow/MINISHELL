/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 00:00:00 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/30 15:28:59 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTIN_H
# define BUILTIN_H

# include "../execution/execution.h"

/* --- BUILTINS --- */

int		builtin_cd(char **argv, t_env **env);
int		builtin_echo(char **argv);
int		builtin_env(char **argv, t_env *env);
int		builtin_exit(char **argv, t_shell *shell);
int		builtin_pwd(char **argv);
int		builtin_unset(char **argv, t_env **env);

/* --- EXPORT --- */

int		print_export(t_env **env);
void	set_exported(t_env *env, char *name);
char	*set_value(char *value, char *equal);
void	add_line(t_env **env, char *name, char *value, char *equal);
int		builtin_export(char **argv, t_env **env);

/* --- PRINT_ERROR --- */
void	print_error(char *cmd, char *dossier, int err, char *error);
void	print_invalid_identifier(char *cmd, char *var);
void	print_invalid_option(char *cmd, char one, char two);

#endif