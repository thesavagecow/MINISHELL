/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lporrett <lporrett@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/20 17:06:01 by lporrett          #+#    #+#             */
/*   Updated: 2026/03/22 12:55:45 by lporrett         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

volatile sig_atomic_t	g_signal = 0;

static void handler_prompt(int sig)
{
    g_signal = sig;
    write(1, "\n", 1);
    rl_replace_line("", 0);
    rl_on_new_line();
    rl_redisplay();
}

static void handler_execution(int sig)
{
    g_signal = sig;
    write(1, "\n", 1);
}

void signals_setup_mode_prompt(void)
{
    struct sigaction sa;

    sa.sa_handler = handler_prompt;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
    signal(SIGQUIT, SIG_IGN);
}

void signals_setup_mode_execution()
{
    struct sigaction sa;

    sa.sa_handler = handler_execution;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
    signal(SIGQUIT, SIG_IGN);
}

void signals_setup_mode_child()
{
    signal(SIGINT, SIG_DFL);
    signal(SIGQUIT, SIG_DFL);
}