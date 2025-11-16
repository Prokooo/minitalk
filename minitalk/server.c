/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jlevy <jlevy@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/14 19:04:19 by jlevy             #+#    #+#             */
/*   Updated: 2024/10/23 16:42:51 by jlevy            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static int	g_value = 1;

void	ft_recp(int sig)
{
	static int				bit;
	static unsigned char	c;

	if (sig == SIGUSR1)
		c = c + g_value;
	bit++;
	if (bit < 8)
		g_value = g_value * 2;
	else
	{
		ft_printf("%c", c);
		bit = 0;
		c = 0;
		g_value = 1;
	}
}

int	main(int argc, char **argv)
{
	int	pid;

	(void)argv;
	if (argc != 1)
	{
		ft_printf("Error\n");
		return (1);
	}
	pid = getpid();
	ft_printf("%d\n", pid);
	while (argc == 1)
	{
		signal(SIGUSR1, ft_recp);
		signal(SIGUSR2, ft_recp);
		pause();
	}
	return (0);
}
