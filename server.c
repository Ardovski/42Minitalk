/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: uozdes <uardaozdes@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 05:10:43 by uozdes            #+#    #+#             */
/*   Updated: 2025/08/28 13:50:54 by uozdes           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include "ft_printf/ft_printf.h"

void	_error(int error_code, char *error, int error_statement)
{
	if (error_code == error_statement)
	{
		ft_printf("%s\n", error);
		exit(1);
	}
}

char	signal_to_char(int signal)
{
	static int	counter = 0;
	static char	character = 0;
	char		ch;

	if (signal == SIGUSR2)
		character |= (1 << (7 - counter));
	counter++;
	if (counter == 8)
	{
		ch = character;
		counter = 0;
		character = 0;
		return (ch);
	}
	return (1);
}

void	signal_action_handler(int signal, siginfo_t *info, void *data)
{
	char	char_character;

	(void)data;
	char_character = signal_to_char(signal);
	if (char_character != 1)
	{
		if (char_character == '\0')
		{
			ft_printf("\n");
			_error(kill(info->si_pid, SIGUSR1), "SIGUSR1 can not sent!", -1);
			return ;
		}
		else
			ft_printf("%c", char_character);
	}
	_error(kill(info->si_pid, SIGUSR2), "SIGUSR2 can not sent!", -1);
}

int	main(int argc, char *argv[])
{
	int					pid;
	struct sigaction	signal_action;

	(void)argv;
	if (argc != 1)
		_error(1, "Incorrect data entry! ./server\n", 1);
	signal_action.sa_flags = SA_SIGINFO;
	signal_action.sa_sigaction = signal_action_handler;
	sigemptyset(&signal_action.sa_mask);
	_error(sigaction(SIGUSR1, &signal_action, NULL), "SIGUSR1 undefined!", -1);
	_error(sigaction(SIGUSR2, &signal_action, NULL), "SIGUSR2 undefined!", -1);
	pid = getpid();
	if (pid <= 0)
		_error(pid, "Invalid PID!\n", pid);
	ft_printf("%d\n", pid);
	while (1)
		pause();
}
