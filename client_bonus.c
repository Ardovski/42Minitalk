/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uozdes <uardaozdes@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/28 13:36:27 by uozdes            #+#    #+#             */
/*   Updated: 2025/08/28 15:24:04 by uozdes           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include "ft_printf/ft_printf.h"
#include "minitalk_bonus.h"

int	g_signal_check = 1;

void	_error(int error_code, char *error, int error_statement)
{
	if (error_code == error_statement)
	{
		ft_printf("%s\n", error);
		exit(1);
	}
}

void	send_bit(int pid, char str)
{
	int	a;
	int	i;

	i = 7;
	a = 0;
	while (i >= 0)
	{
		a = (str >> i) & 1;
		g_signal_check = 0;
		if (a == 0)
			_error(kill(pid, SIGUSR1), "Signal could not be sent!\n", -1);
		else
			_error(kill(pid, SIGUSR2), "Signal could not be sent!\n", -1);
		while (!g_signal_check)
			pause();
		i--;
	}
}

void	char_to_signal(int pid, char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		send_bit(pid, str[i]);
		i++;
	}
	send_bit(pid, '\0');
}

void	signal_action_handler(int signal, siginfo_t *info, void *data)
{
	(void)data;
	(void)info;
	if (signal == SIGUSR1)
	{
		ft_printf("Text is over.\n");
		g_signal_check = 1;
	}
	if (signal == SIGUSR2)
		g_signal_check = 1;
}

int	main(int argc, char *argv[])
{
	int					pid;
	char				*str;
	struct sigaction	signal_action;

	if (argc != 3)
		_error(argc, "Incorrect data entry! ./client [PID] [TEXT]\n", argc);
	pid = ft_atoi(argv[1]);
	if (pid <= 0)
		_error(pid, "Invalid PID!\n", pid);
	signal_action.sa_flags = SA_SIGINFO;
	signal_action.sa_sigaction = signal_action_handler;
	sigemptyset(&signal_action.sa_mask);
	_error(sigaction(SIGUSR1, &signal_action, NULL), "SIGUSR1 undefined!", -1);
	_error(sigaction(SIGUSR2, &signal_action, NULL), "SIGUSR2 undefined!", -1);
	str = argv[2];
	char_to_signal(pid, str);
	return (0);
}
