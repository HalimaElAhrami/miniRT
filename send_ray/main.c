/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lasoubai <lasoubai@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 07:34:48 by lasoubai          #+#    #+#             */
/*   Updated: 2026/01/13 22:10:24 by lasoubai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../miniRT.h"


t_info  *init_info(void)
{
    t_info *info;
    info = malloc(sizeof(t_info));
    if (!info)
        return (NULL);
    ft_bzero(info, sizeof(t_info));
    return (info);
}

int main (int ac, char **av)
{
    t_info *info;
    t_mlx *mx;
    
    if (ac != 2)
        return (1);
    info = init_info();
    if (!info)
        return (1);
    if(read_file(av[1],&info))
    {
        printf("reading file fail\n");
        return (1);
    }
    mx = malloc(sizeof(t_mlx));
    if (!mx)
        return (1);
    ft_bzero(mx, sizeof(t_mlx));
    mx->name = av[1];
    mx->info = info;
    ft_init(mx);
    ft_put(mx, info);
    ft_evant(mx);
    mlx_loop(mx->mlx_c);
    //free info
    return (0);
}
