/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_obj.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lasoubai <lasoubai@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 17:13:56 by lasoubai          #+#    #+#             */
/*   Updated: 2026/01/06 21:00:00 by lasoubai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../miniRT.h"



int check_store_sp(char **sp_line, t_info **scene_inf, int *i_obj)
{
    char **sp_coord;
    char **sp_color;
    int i;
    int j = i_obj[0];

    if (check_nb_arg(sp_line, 4))
        return (1);
    sp_coord = ft_split(sp_line[1], ',');
    sp_color = ft_split(sp_line[3], ',');
    if (!sp_coord || !sp_color)
        return (1);
    i = 0;
    while (sp_coord[i] && sp_color[i] && sp_color[i][0] != '\n')
    {   
            if (!check_num(sp_coord[i]) && !check_num(sp_color[i]))
                i++;
            else 
                break;
    }
    if (i != 3)
        return (1);
    (*scene_inf)->sp[j].ray = ft_atof(sp_line[2]) / 2;
    store_info_sp(scene_inf,sp_coord,sp_color);
    if (check_color((*scene_inf)->sp[j].color.r, (*scene_inf)->sp[j].color.g, (*scene_inf)->sp[j].color.b))
        return (1); 
    return (0);
}
int check_store_pl(char **sp_line, t_info **scene_inf, int *i_obj)
{
    char **sp_coord;
    char **sp_color;
    char **sp_nrml_v;
    int i;
    int j = i_obj[1];

   if (check_nb_arg(sp_line, 4))
        return (1);
    sp_coord = ft_split(sp_line[1], ',');
    sp_nrml_v = ft_split(sp_line[2], ',');
    sp_color = ft_split(sp_line[3], ',');
    if (!sp_coord || !sp_color || !sp_nrml_v)
        return (1);
    i = 0;
    while (sp_coord [i] && sp_color[i] && sp_nrml_v[i]
        && sp_color[i][0] != '\n')
    {   
            if (!check_num(sp_coord[i]) && !check_num(sp_color[i]) 
            && !check_num(sp_nrml_v[i]))
                i++;
            else 
                break;
    }
    if (i != 3)
        return (1);
    if (check_color((*scene_inf)->pl[j].color.r, (*scene_inf)->pl[j].color.g, (*scene_inf)->pl[j].color.b))
        return (1); 
    if (check_coord((*scene_inf)->pl[j].normal_v.x,(*scene_inf)->pl[j].normal_v.y,(*scene_inf)->pl[j].normal_v.z))
        return(1);
    // (*scene_inf)->pl.posit.x = ft_atof(sp_coord[0]);
    // (*scene_inf)->pl.posit.y = ft_atof(sp_coord[1]);
    // (*scene_inf)->pl.posit.z = ft_atof(sp_coord[2]);
    // (*scene_inf)->pl.normal_v.x = ft_atof(sp_nrml_v[0]);
    // (*scene_inf)->pl.normal_v.y = ft_atof(sp_nrml_v[1]);
    // (*scene_inf)->pl.normal_v.z = ft_atof(sp_nrml_v[2]);
    // (*scene_inf)->pl.color.r = ft_atof(sp_color[0]);
    // (*scene_inf)->pl.color.g = ft_atof(sp_color[1]);
    // (*scene_inf)->pl.color.b = ft_atof(sp_color[2]);
    store_pl_info(scene_inf,sp_coord,sp_nrml_v,sp_color);
    return (0);
}
int check_store_cy(char **sp_line, t_info **scene_inf, int *i_obj)
{
    char **sp_coord;
    char **sp_color;
    char **sp_nrml_v;
    int i;
    int j = i_obj[2];

    if (check_nb_arg(sp_line, 6))
        return (1);
    
    sp_coord = ft_split(sp_line[1], ',');
    sp_nrml_v = ft_split(sp_line[2], ',');
    sp_color = ft_split(sp_line[5], ',');
    if (!sp_coord || !sp_color || !sp_nrml_v)
        return (1);
     i = 0;
    while (sp_coord [i] && sp_color[i] && sp_nrml_v[i]
        &&  sp_color[i][0] != '\n')
    {   
            if (!check_num(sp_coord[i]) && !check_num(sp_color[i]) 
            && !check_num(sp_nrml_v[i]))
                i++;
            else 
                break;
    }
    if (i != 3)
        return (1);
    if (check_color((*scene_inf)->cy[j].color.r, (*scene_inf)->cy[j].color.g, (*scene_inf)->cy[j].color.b))
        return (1); 
    if (check_coord((*scene_inf)->cy->axis_v.x,
    (*scene_inf)->cy[j].axis_v.y,(*scene_inf)->cy[j].axis_v.z))
        return(1);
        
    (*scene_inf)->cy[j].ray = ft_atof(sp_line[3]) / 2;
    (*scene_inf)->cy[j].height = ft_atof(sp_line[4]);
    // (*scene_inf)->cy.center.x = ft_atof(sp_coord[0]);
    // (*scene_inf)->cy.center.y = ft_atof(sp_coord[1]);
    // (*scene_inf)->cy.center.z = ft_atof(sp_coord[2]);
    // (*scene_inf)->cy.axis_v.x = ft_atof(sp_nrml_v[0]);
    // (*scene_inf)->cy.axis_v.y = ft_atof(sp_nrml_v[1]);
    // (*scene_inf)->cy.axis_v.z = ft_atof(sp_nrml_v[2]);
    // (*scene_inf)->cy.color.r = ft_atof(sp_color[0]);
    // (*scene_inf)->cy.color.g = ft_atof(sp_color[1]);
    // (*scene_inf)->cy.color.b = ft_atof(sp_color[2]);
    store_cy_info(scene_inf,sp_coord,sp_nrml_v,sp_color);
    
    return (0);
}