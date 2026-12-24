/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/26 14:56:41 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:26:56 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

#define BIT_DELAY_US 1000

/*
	Sends the 8 bits of a byte, lowest bit first: SIGUSR1 is 1, SIGUSR2 is 0.
*/
static int	send_byte(pid_t server_pid, unsigned char byte)
{
	int	bit;
	int	signal;

	bit = 0;
	while (bit < 8)
	{
		signal = SIGUSR2;
		if ((byte >> bit) & 1)
			signal = SIGUSR1;
		if (kill(server_pid, signal) == -1)
			return (0);
		usleep(BIT_DELAY_US);
		bit++;
	}
	return (1);
}

/*
	The '\0' at the end of the message is sent too, it tells the server that
	the message is complete.
*/
static int	send_message(pid_t server_pid, char *message)
{
	while (*message)
	{
		if (!send_byte(server_pid, *message))
			return (0);
		message++;
	}
	return (send_byte(server_pid, '\0'));
}

int	main(int argc, char **argv)
{
	pid_t	server_pid;

	if (argc != 3)
		return (ft_printf("Usage: ./client server_pid message\n"), 1);
	server_pid = ft_atoi(argv[1]);
	if (server_pid <= 0)
		return (ft_printf("Error: invalid PID\n"), 1);
	if (!send_message(server_pid, argv[2]))
		return (ft_printf("Error: cannot reach the server\n"), 1);
	return (0);
}
