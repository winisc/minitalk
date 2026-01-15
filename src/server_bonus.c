/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wini <wini@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/20 01:31:16 by wini              #+#    #+#             */
/*   Updated: 2026/01/12 20:41:09 by wini             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static void	handle_bit(int bit, pid_t pid_client)
{
	static unsigned char	current_char = 0;
	static int				bit_count = 0;

	current_char = (current_char << 1) | (bit & 1);
	bit_count++;
	if (bit_count == 8)
	{
		write(1, &current_char, 1);
		if (current_char == '\n')
			kill(pid_client, SIGUSR2);
		bit_count = 0;
		current_char = 0;
	}
}

void	signal_handler(int signal, siginfo_t *info, void *context)
{
	static pid_t	pid_client;

	(void)context;
	if (info->si_pid != 0)
		pid_client = info->si_pid;
	if (signal == SIGUSR1)
		handle_bit(1, pid_client);
	else if (signal == SIGUSR2)
		handle_bit(0, pid_client);
	kill(pid_client, SIGUSR1);
}

int	main(int argc, char **argv)
{
	struct sigaction	sa;

	(void)argv;
	if (argc != 1)
	{
		ft_printf("Use: ./server");
		return (0);
	}
	sa.sa_sigaction = signal_handler;
	sa.sa_flags = SA_SIGINFO;
	sigemptyset(&sa.sa_mask);
	ft_printf("Server Bonus PID: %d\n", getpid());
	ft_printf("Waiting for messages...\n");
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	while (1)
		pause();
	return (0);
}
