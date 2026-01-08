/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_fcts.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lasoubai <lasoubai@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/01 15:06:38 by lasoubai          #+#    #+#             */
/*   Updated: 2026/01/06 10:28:11 by lasoubai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../miniRT.h"


int check_store_A(char **sp_line, t_info **scene_inf)
{
    char **sp_clor;
    int i;
    static int rep = 0;
   
    if (rep == 1)
    {
        printf("repeated A\n");
         return (1);
    }
    rep += 1;
    if (check_nb_arg(sp_line, 3))
         return (1);
    sp_clor = NULL;
    if (!ft_strchr(sp_line[2], ','))
        return (1);
    sp_clor = ft_split(sp_line[2], ',');
    if (!sp_clor)
        return (1);
    i = 0;
    while(sp_clor[i] && sp_clor[i][0] != '\n')
    {
        if (!check_num(sp_clor[i]))
            i++;
        else 
            break;
    } 
    if (i != 3)
        return (1);
    (*scene_inf)->Ambient.ratio = ft_atof(sp_line[1]);
    if ((*scene_inf)->Ambient.ratio > 1.0 || (*scene_inf)->Ambient.ratio < 0.0)
        return (1);
    (*scene_inf)->Ambient.color.r = ft_atoi(sp_clor[0]);
    (*scene_inf)->Ambient.color.g = ft_atoi(sp_clor[1]);
    (*scene_inf)->Ambient.color.b = ft_atoi(sp_clor[2]);
     if (check_color((*scene_inf)->Ambient.color.r,
     (*scene_inf)->Ambient.color.g, (*scene_inf)->Ambient.color.b))
     {
          return (1); 
     }
    // free_arr(sp_clor);//implemment
    return (0);
}

int check_stor_c(char **sp_line, t_info **scene_inf)
{
    char **sp_coord;
    char ** sp_n_v;
    int i;
    static int rep = 0;

    if (rep == 1)
    {
        printf("repeted C");
         return (1);
    } 
    rep += 1;
    if (check_nb_arg(sp_line, 4))
        return (1);
    if (check_num(sp_line[3]) || sp_line[3][0] == '\n')
        return (1);
    (*scene_inf)->camera.Fov = ft_atof(sp_line[3]);
    if ((*scene_inf)->camera.Fov > 180 || (*scene_inf)->camera.Fov < 0)
        return (1);
    sp_coord = ft_split(sp_line[1], ',');  
    sp_n_v = ft_split(sp_line[2], ',');
    if (!sp_coord || !sp_n_v)
        return (1);
    i = 0;
    while (sp_coord[i] && sp_n_v[i] && sp_n_v[i][0] != '\n')
    {
         if (!check_num(sp_coord[i]) && !check_num(sp_n_v[i]))
                i++;
            else 
                break;
    }
    if (i != 3)
        return (1);
    store_camera_info(scene_inf, sp_coord,sp_n_v);
    if (check_coord((*scene_inf)->camera.forward.x,(*scene_inf)->camera.forward.y,(*scene_inf)->camera.forward.z))
        return(1);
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
      i = 0;
    while (sp_light_p[i] && sp_color[i] && sp_color[i][0] != '\n')
    {
         if (!check_num(sp_light_p[i]) && !check_num(sp_color[i]))
                i++;
            else 
                break;
    }
    if (i != 3)
        return (1); 
    store_light_info(sp_light_p,sp_color,scene_inf);
    if (check_num(sp_line[2]))
        return (1);
     (*scene_inf)->light.ratio = ft_atof(sp_line[2]);
    if ((*scene_inf)->light.ratio > 1.0 || (*scene_inf)->light.ratio < 0.0)
        return (1);
    if (check_color((*scene_inf)->light.color.r, (*scene_inf)->light.color.g, (*scene_inf)->light.color.b))
        return (1); 
    return (0);
}
