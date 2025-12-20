/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wini <wini@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/20 01:31:16 by wini              #+#    #+#             */
/*   Updated: 2025/12/20 12:21:16 by wini             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static void	ft_handle_bit(int bit)
{
	static unsigned char	current_char = 0;
	static int				bit_count = 0;

	current_char = (current_char << 1) | (bit & 1);
	bit_count++;
	if (bit_count == 8)
	{
		write(1, &current_char, 1);
		current_char = 0;
		bit_count = 0;
	}
}

void	ft_signal_handler(int signum)
{
	if (signum == SIGUSR1)
		ft_handle_bit(1);
	else if (signum == SIGUSR2)
		ft_handle_bit(0);
}

int	main(int argc, char **argv)
{
	(void)argv;
	if (argc != 1)
	{
		ft_printf("Use: ./server");
		return (0);
	}
	ft_printf("Server PID: %d\n", getpid());
	ft_printf("Waiting for messages...\n");
	signal(SIGUSR1, ft_signal_handler);
	signal(SIGUSR2, ft_signal_handler);
	while (1)
		pause();
	return (0);
}
