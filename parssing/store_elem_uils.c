/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   store_elem_uils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lasoubai <lasoubai@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 10:17:35 by lasoubai          #+#    #+#             */
/*   Updated: 2026/01/17 14:09:56 by lasoubai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../miniRT.h"

void store_light_info(char **sp_light_p, char **sp_color, t_info **scene_inf)
{
    (*scene_inf)->light.posit.x = ft_atof(sp_light_p[0]);
    (*scene_inf)->light.posit.y = ft_atof(sp_light_p[1]);
    (*scene_inf)->light.posit.z = ft_atof(sp_light_p[2]);
    (*scene_inf)->light.color.r = ft_atoi(sp_color[0]);
    (*scene_inf)->light.color.g = ft_atoi(sp_color[1]);
    (*scene_inf)->light.color.b = ft_atoi(sp_color[2]);

}

void store_camera_info(t_info **scene_inf, char **sp_coord, char **sp_n_v)
{
	(*scene_inf)->camera.posit.x = ft_atof(sp_coord[0]);
    (*scene_inf)->camera.posit.y = ft_atof(sp_coord[1]);
    (*scene_inf)->camera.posit.z = ft_atof(sp_coord[2]);
	(*scene_inf)->camera.forward.x = ft_atof(sp_n_v[0]);
    (*scene_inf)->camera.forward.y = ft_atof(sp_n_v[1]);
    (*scene_inf)->camera.forward.z = ft_atof(sp_n_v[2]);
}

int store_ambient(char **sp_clor, t_info **scene_inf, char **sp_line)
{
    int i ;
    
    i = 0;
    while (sp_clor[i] && sp_clor[i][0] != '\n')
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
     ft_free_ptr_array(sp_clor);
     return(0);
}

int stor_camera(char ** sp_n_v,char **sp_coord,t_info **scene_inf)
{
    int i;
    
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
    if (check_coord((*scene_inf)->camera.forward.x,
        (*scene_inf)->camera.forward.y,(*scene_inf)->camera.forward.z))
        return(1);
    ft_free_ptr_array(sp_n_v);
    ft_free_ptr_array(sp_coord);
    return(0);
}

int store_light(char **sp_light_p, char **sp_color, t_info **inf,char **sp_line)
{
    int i;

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
    store_light_info(sp_light_p,sp_color,inf);
    if (check_num(sp_line[2]))
        return (1);
     (*inf)->light.ratio = ft_atof(sp_line[2]);
    if ((*inf)->light.ratio > 1.0 || (*inf)->light.ratio < 0.0)
        return (1);
    if (check_color((*inf)->light.color.r, 
    (*inf)->light.color.g, (*inf)->light.color.b))
        return (1);
    ft_free_ptr_array(sp_light_p);
    ft_free_ptr_array(sp_color);
    return(0);
}
