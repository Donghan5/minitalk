/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/26 14:56:24 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:26:56 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk_bonus.h"

#define ACK_CHECK_US 100
#define ACK_MAX_CHECKS 10000

static volatile sig_atomic_t	g_server_answer;

static void	receive_answer(int signal)
{
	g_server_answer = signal;
}

/*
	Sends one bit and waits until the server confirms it, so the speed adapts
	to the server and no bit can be lost.
	Returns the answer of the server, or 0 if there is none.
*/
static int	send_bit(pid_t server_pid, int is_one)
{
	int	signal;
	int	checks;

	signal = SIGUSR2;
	if (is_one)
		signal = SIGUSR1;
	g_server_answer = 0;
	if (kill(server_pid, signal) == -1)
		return (0);
	checks = 0;
	while (!g_server_answer && checks < ACK_MAX_CHECKS)
	{
		usleep(ACK_CHECK_US);
		checks++;
	}
	return (g_server_answer);
}

/*
	Sends every byte, lowest bit first, including the '\0' at the end.
	The server answers the last bit of the message with SIGUSR2.
*/
static int	send_message(pid_t server_pid, char *message)
{
	int	answer;
	int	bit;
	int	i;

	i = -1;
	answer = SIGUSR1;
	while (i < 0 || message[i])
	{
		i++;
		bit = 0;
		while (bit < 8 && answer)
		{
			answer = send_bit(server_pid, (message[i] >> bit) & 1);
			bit++;
		}
		if (!answer)
			return (0);
	}
	return (answer == SIGUSR2);
}

int	main(int argc, char **argv)
{
	pid_t				server_pid;
	struct sigaction	action;

	if (argc != 3)
		return (ft_printf("Usage: ./client_bonus server_pid message\n"), 1);
	server_pid = ft_atoi(argv[1]);
	if (server_pid <= 0)
		return (ft_printf("Error: invalid PID\n"), 1);
	action.sa_handler = receive_answer;
	action.sa_flags = 0;
	sigemptyset(&action.sa_mask);
	sigaction(SIGUSR1, &action, NULL);
	sigaction(SIGUSR2, &action, NULL);
	if (!send_message(server_pid, argv[2]))
		return (ft_printf("Error: no answer from the server\n"), 1);
	ft_printf("Message received by the server\n");
	return (0);
}
