/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lasoubai <lasoubai@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 07:34:48 by lasoubai          #+#    #+#             */
/*   Updated: 2026/01/17 14:20:11 by lasoubai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../miniRT.h"

t_info	*init_info(void)
{
	t_info	*info;

	info = malloc(sizeof(t_info));
	if (!info)
		return (NULL);
	return (info);
}

int	main(int ac, char **av)
{
	t_info	*info;
	// t_mlx	*mx;

	if (ac != 2)
		return (1);
	if (W == 0 || H == 0)
		return ((printf("H = 0 or W = 0\n"), 1));
	info = init_info();
	if (!info)
		return (1);
	if (read_file(av[1], &info))
		return ((printf("reading file fail\n"), 1));
	// mx = malloc(sizeof(t_mlx));
	// if (!mx)
	// 	return ((ft_free_info(&info), 1));
	// ft_bzero(mx, sizeof(t_mlx));
	// mx->name = av[1];
	// mx->info = info;
	// ft_init(mx);
	// ft_put(mx, info);
	// ft_evant(mx);
	// mlx_loop(mx->mlx_c);
	return (0);
}
