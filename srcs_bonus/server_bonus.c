/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/26 14:56:20 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:27:29 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk_bonus.h"

/*
	Prints a complete byte and returns the signal that confirms it: SIGUSR2 for
	the '\0' at the end of a message, SIGUSR1 for any other byte.
*/
static int	print_byte(unsigned char byte)
{
	if (byte == '\0')
	{
		ft_putchar_fd('\n', STDOUT_FILENO);
		return (SIGUSR2);
	}
	ft_putchar_fd(byte, STDOUT_FILENO);
	return (SIGUSR1);
}

/*
	Adds one bit to the current byte and confirms it to the client.
	If another client starts, the unfinished byte of the previous one is lost.
*/
static void	receive_bit(int signal, siginfo_t *info, void *context)
{
	static unsigned char	byte;
	static int				bit;
	static pid_t			client_pid;
	int						answer;

	(void)context;
	if (info->si_pid != client_pid || bit == 8)
	{
		byte = 0;
		bit = 0;
	}
	client_pid = info->si_pid;
	if (signal == SIGUSR1)
		byte |= 1 << bit;
	bit++;
	answer = SIGUSR1;
	if (bit == 8)
		answer = print_byte(byte);
	kill(client_pid, answer);
}

int	main(void)
{
	struct sigaction	action;

	action.sa_sigaction = receive_bit;
	action.sa_flags = SA_SIGINFO | SA_RESTART;
	sigemptyset(&action.sa_mask);
	sigaddset(&action.sa_mask, SIGUSR1);
	sigaddset(&action.sa_mask, SIGUSR2);
	sigaction(SIGUSR1, &action, NULL);
	sigaction(SIGUSR2, &action, NULL);
	ft_printf("Server PID: %d\n", getpid());
	while (1)
		pause();
}
