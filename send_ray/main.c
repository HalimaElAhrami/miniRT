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
    {// should i specify how mny zero in float nbrs
        printf("reading file fail\n");
        return (1);
    }
    
    // printf("+++++++++++++++Ambient++++++++++++++\n");
    // printf("ratio = %f\n",info->Ambient.ratio);
    // printf("color = (%d,%d,%d)\n",info->Ambient.color.r,info->Ambient.color.g,info->Ambient.color.b);
    
    // printf("+++++++++++++++Camera++++++++++++++\n");
    // printf("position = (%f,%f,%f)\n",info->camera.posit.x,info->camera.posit.y,info->camera.posit.z);
    // printf("forward = (%f,%f,%f)\n",info->camera.forward.x,info->camera.forward.y,info->camera.forward.z);
    // printf("FOV = %f\n",info->camera.Fov);
    
    // printf("+++++++++++++++Light++++++++++++++\n");
    // printf("position = (%f,%f,%f)\n",info->light.posit.x,info->light.posit.y,info->light.posit.z);
    // printf("forward = (%f,%f,%f)\n",info->light.forward.x,info->light.forward.y,info->light.forward.z);
    // printf("ratio = %f\n",info->light.ratio);
    // printf("color = (%d,%d,%d)\n",info->light.color.r,info->light.color.g,info->light.color.b);
    
    
    // while (info->sp)
    // {
    //     printf("==========sp============\n");
    //     printf("center (%f,%f,%f)\n",info->sp->center.x,info->sp->center.y,info->sp->center.z);
    //     printf("ray = %f\n",info->sp->ray);
    //     printf("color = (%d,%d,%d)\n",info->sp->color.r,info->sp->color.g,info->sp->color.b);
    //     info->nb_sp++;
    //     info->sp = info->sp->next;
    // }printf("======================\n");
    // printf("nbr of sp = %d\n",info->nb_sp);
    // while (info->cy)
    // {
    //     printf("==========cy============\n");
    //     printf("center (%f,%f,%f)\n",info->cy->center.x,info->cy->center.y,info->cy->center.z);
    //     printf("ray = %f\n",info->cy->ray);
    //     printf("hight = %f\n",info->cy->height);
    //     printf("axis vecteur = (%f,%f,%f)\n",info->cy->axis_v.x,info->cy->axis_v.y,info->cy->axis_v.z);
    //     printf("color = (%d,%d,%d)\n",info->cy->color.r,info->cy->color.g,info->cy->color.b);
        
    //     info->nb_cy++;
    //     info->cy = info->cy->next;
    // } printf("======================\n");
    // printf("nbr of cy = %d\n",info->nb_cy);
    // while (info->pl)
    // {
    //     printf("==========pl============\n");
    //     printf("position = (%f,%f,%f)\n",info->pl->posit.x,info->pl->posit.y,info->pl->posit.z);
    //     printf("normal vect= (%f,%f,%f)\n",info->pl->normal_v.x,info->pl->normal_v.y,info->pl->normal_v.z);
    //     printf("color = (%d,%d,%d)\n",info->pl->color.r,info->pl->color.g,info->pl->color.b);
       
    //     info->nb_pl++;
    //     info->pl = info->pl->next;
    // }  printf("======================\n");
    // printf("nbr of pl = %d\n",info->nb_pl);
     
    mx = malloc(sizeof(t_mlx));
    if (!mx)
        return (1);
    ft_bzero(mx, sizeof(t_mlx));
    mx->name = av[1];
    ft_init(mx);
    ft_put(mx, info);
    ft_evant(mx);
    mlx_loop(mx->mlx_c);
    //free info
    return (0);
}
