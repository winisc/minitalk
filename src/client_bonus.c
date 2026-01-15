/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wini <wini@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 19:45:46 by bmoreira          #+#    #+#             */
/*   Updated: 2026/01/12 01:12:37 by wini             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static volatile sig_atomic_t	g_flag;

void	send_bits(int pid, unsigned char c)
{
	int	i;
	int	bit;

	i = 7;
	while (i >= 0)
	{
		bit = (c >> i) & 1;
		if (bit == 1)
			kill(pid, SIGUSR1);
		else
			kill(pid, SIGUSR2);
		while (g_flag == 0)
			usleep(1);
		g_flag = 0;
		i--;
	}
}

void	send_msg(int pid, unsigned char *msg)
{
	int	i;

	i = 0;
	while (msg[i])
	{
		send_bits(pid, msg[i]);
		i++;
	}
	send_bits(pid, '\n');
}

void	handler_client(int signal)
{
	if (signal == SIGUSR1)
		g_flag = 1;
	else if (signal == SIGUSR2)
	{
		ft_printf("\nMessage is well received by Server!\n");
		exit(0);
	}
}

int	main(int argc, char *argv[])
{
	pid_t	pid_server;

	if (argc != 3)
	{
		ft_printf("Use: ./client <pid> <message>\n");
		return (1);
	}
	pid_server = ft_atoi(argv[1]);
	if (pid_server <= 0)
	{
		ft_printf("Invalid PID\n");
		return (1);
	}
	signal(SIGUSR1, handler_client);
	signal(SIGUSR2, handler_client);
	send_msg(pid_server, (unsigned char *)argv[2]);
	return (0);
}
