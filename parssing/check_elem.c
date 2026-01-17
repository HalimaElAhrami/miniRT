/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_elem.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lasoubai <lasoubai@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/01 15:06:38 by lasoubai          #+#    #+#             */
/*   Updated: 2026/01/17 14:30:35 by lasoubai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../miniRT.h"


int check_store_A(char **sp_line, t_info **scene_inf)
{
    char **sp_clor;
    int i;
    static int rep = 0;
    
    sp_clor = NULL;
    if (rep == 1 || check_nb_arg(sp_line, 3) || !ft_strchr(sp_line[2], ','))
    {
        printf("repeated A\n");
         return (1);
    }
    rep += 1;
    sp_clor = ft_split(sp_line[2], ',');
    if (!sp_clor)
    {
        return (1);
    }
    if (store_ambient(sp_clor, scene_inf,sp_line))
    {
        ft_free_ptr_array(sp_clor);
        return(1);
    }
    return (0);
}

int check_stor_c(char **sp_line, t_info **scene_inf)
{
    char **sp_coord;
    char ** sp_n_v;
    int i;
    static int rep = 0;

    if (rep == 1 || check_nb_arg(sp_line, 4)||
        check_num(sp_line[3]) || sp_line[3][0] == '\n')
    {
        printf("repeted C");
        return (1);
    } 
    rep += 1;
    (*scene_inf)->camera.Fov = ft_atof(sp_line[3]);
    if ((*scene_inf)->camera.Fov > 180 || (*scene_inf)->camera.Fov < 0)
        return (1);
    sp_coord = ft_split(sp_line[1], ',');  
    sp_n_v = ft_split(sp_line[2], ',');
    if (!sp_coord || !sp_n_v)
        return (1);
    if (stor_camera(sp_n_v, sp_coord, scene_inf))
    {
        ft_free_ptr_array(sp_n_v);
        ft_free_ptr_array(sp_coord);
        return (1);
    }
    return (0);
}

int check_store_l(char **sp_line, t_info **scene_inf)
{
    char **sp_light_p;
    char **sp_color;
    int i;
    static int rep = 0;

    if (rep == 1)
    {
        printf("repeted L");
         return (1);
    }
    rep += 1;
    if (check_nb_arg(sp_line, 4))
        return (1);
    sp_light_p = ft_split(sp_line[1], ',');
    sp_color = ft_split(sp_line[3], ',');
    if (!sp_light_p || !sp_color)
        return (1);
    if (store_light(sp_light_p, sp_color,scene_inf,sp_line))
    {
        ft_free_ptr_array(sp_light_p);
        ft_free_ptr_array(sp_color);
        return(1);
    }
    return (0);
}
