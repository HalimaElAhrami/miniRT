/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_obj.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lasoubai <lasoubai@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/09 17:13:56 by lasoubai          #+#    #+#             */
/*   Updated: 2026/01/13 22:07:01 by lasoubai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../miniRT.h"



int check_store_sp(char **sp_line, t_info **scene_inf)
{
    char **sp_coord;
    char **sp_color;
    t_sp sp;
    int i;
   
    // if (check_nb_arg(sp_line, 4))
    //     return (1);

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
    sp.ray = ft_atof(sp_line[2]) / 2;
    store_info_sp(&sp,sp_coord,sp_color);
    
    if (check_color(sp.color.r, sp.color.g, sp.color.b))
       return (1); 
       t_sp* tmp = (*scene_inf)->sp;
    if((*scene_inf)->sp)
    {
         while((*scene_inf)->sp->next)
            (*scene_inf)->sp =(*scene_inf)->sp->next;
        (*scene_inf)->sp->next = new_sp_node(sp);  
    (*scene_inf)->sp = tmp;
    }
    else
          (*scene_inf)->sp = new_sp_node(sp); 
        
       
    return (0);
}
int check_store_pl(char **sp_line, t_info **scene_inf)
{
    char **sp_coord;
    char **sp_color;
    char **sp_nrml_v;
    int i;
    t_pl pl;

//    if (check_nb_arg(sp_line, 4))
//         return (1);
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
    store_pl_info(&pl,sp_coord,sp_nrml_v,sp_color);
    if (check_color(pl.color.r, pl.color.g, pl.color.b))
        return (1); 
    if (check_coord(pl.normal_v.x,pl.normal_v.y,pl.normal_v.z))
        return(1);
   t_pl* tmp = (*scene_inf)->pl;
            if ((*scene_inf)->pl)
            {
                while ((*scene_inf)->pl->next)
                        (*scene_inf)->pl = (*scene_inf)->pl->next;
                (*scene_inf)->pl->next = new_pl_node(pl);  
            (*scene_inf)->pl =  tmp;          
            }
            else
                (*scene_inf)->pl = new_pl_node(pl);
    return (0);
}
int check_store_cy(char **sp_line, t_info **scene_inf)
{
    char **sp_coord;
    char **sp_color;
    char **sp_nrml_v;
    int i;
    t_cy cy;

    // if (check_nb_arg(sp_line, 6))
    //     return (1);
    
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
    store_cy_info(&cy,sp_coord,sp_nrml_v,sp_color);
    if (check_color(cy.color.r, cy.color.g, cy.color.b))
        return (1); 
    if (check_coord(cy.axis_v.x,cy.axis_v.y,cy.axis_v.z))
        return(1);
    cy.ray = ft_atof(sp_line[3]) / 2;
    cy.height = ft_atof(sp_line[4]);
  t_cy* tmp = (*scene_inf)->cy;
    if((*scene_inf)->cy)
    {
        while((*scene_inf)->cy->next)
            (*scene_inf)->cy = (*scene_inf)->cy->next;
        (*scene_inf)->cy->next = new_cy_node(cy);
        (*scene_inf)->cy = tmp;
    }
    else
    {
        (*scene_inf)->cy = new_cy_node(cy);
    }
    
    return (0);
}