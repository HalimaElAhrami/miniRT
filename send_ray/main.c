/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lasoubai <lasoubai@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 07:34:48 by lasoubai          #+#    #+#             */
/*   Updated: 2026/01/06 21:18:47 by lasoubai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../miniRT.h"


t_info  *init_info(void)
{
    t_info *info;
    info = malloc(sizeof(t_info));
    if (!info)
        return (0);
    return (info);
}

int main (int ac, char **av)
{
    t_info *scene_info;
    void *mlx;
    void *win;
    int x;
    int y;
    t_ray ray;
    
    if (ac != 2)
        return -1;
   scene_info = init_info();

    read_file(av[1],&scene_info);

//    printf("ratio = %f,  cy_centter = %f/n",scene_info->Ambient.ratio,scene_info->cy.center.x);
    
    x = y = 0;

    mlx = mlx_init();
    win = mlx_new_window(mlx, W,H,"cyrcle");
    while (x < W)
    {
        y = 0;
        while(y < H)
        {
            ray = send_ray( x,  y,  *scene_info);
            if (ray.t > 0)
            {
                mlx_pixel_put(mlx,win,x,y,0xFF0000);
                // return 0;
            }
            y++;
        }
        x++;
    }
    mlx_loop(mlx);
    //free info
    return (0);
}
