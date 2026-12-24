/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/26 14:56:33 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:26:56 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

/*
	Adds one bit to the current byte and prints the byte once it is complete.
*/
static void	receive_bit(int signal)
{
	static unsigned char	byte;
	static int				bit;

	if (signal == SIGUSR1)
		byte |= 1 << bit;
	bit++;
	if (bit < 8)
		return ;
	if (byte == '\0')
		byte = '\n';
	ft_putchar_fd(byte, STDOUT_FILENO);
	byte = 0;
	bit = 0;
}

int	main(void)
{
	struct sigaction	action;

	action.sa_handler = receive_bit;
	action.sa_flags = SA_RESTART;
	sigemptyset(&action.sa_mask);
	sigaddset(&action.sa_mask, SIGUSR1);
	sigaddset(&action.sa_mask, SIGUSR2);
	sigaction(SIGUSR1, &action, NULL);
	sigaction(SIGUSR2, &action, NULL);
	ft_printf("Server PID: %d\n", getpid());
	while (1)
		pause();
}
