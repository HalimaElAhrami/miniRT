/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pars.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lasoubai <lasoubai@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 07:57:51 by lasoubai          #+#    #+#             */
/*   Updated: 2026/01/17 14:30:49 by lasoubai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../miniRT.h"

static int pars_object( t_info **scene_inf, char **sp_line)
{
    if (sp_line[0][0] == 's' && sp_line[0][1] == 'p' )
    {
        if (check_store_sp(sp_line,scene_inf))
        {
            ft_free_info(scene_inf);
            printf("invalide sp\n");
            return (1);
        }
    }
    else if (sp_line[0][0] == 'p' && sp_line[0][1] == 'l')
    {
        if (check_store_pl(sp_line,scene_inf))
        {
            ft_free_info(scene_inf);
            printf("invalide pl\n");
             return (1);
        }
    }
    else if (sp_line[0][0] == 'c' && sp_line[0][1] == 'y')
    {
        if (check_store_cy(sp_line,scene_inf))
        {
            ft_free_info(scene_inf);
            printf("invalide cy\n");
             return (1);
        }
    }
    return(0);
}

static int pars_paramt(t_info **scene_inf,char **sp_line)
{
    if (sp_line[0][0] == 'A')
    { 
        if (check_store_A(sp_line, scene_inf))
        {
            ft_free_info(scene_inf);
            return (1);
        }
    }
    else if (sp_line[0][0] == 'C')
    {
        if (check_stor_c(sp_line,scene_inf))
        {
            ft_free_info(scene_inf);
            return (1);
        }
    }
     else if (sp_line[0][0] == 'L')
    {
         if (check_store_l(sp_line,scene_inf))
         {
            ft_free_info(scene_inf);
            return (1);
         }
    }
    return (0);
}
int pars(char *line , t_info **scene_inf)
{
    char **sp_line;
    int i;

    i = 0;
    while(line[i] == ' ')
        i++;
    line = &line[i];
    if (line[i] == '\0' || line[i] == '\n')
        return (0);
    sp_line = NULL;
    sp_line = ft_split(line, ' ');
    if (!sp_line)
        return (1);
    if (pars_paramt(scene_inf, sp_line) || pars_object(scene_inf, sp_line))
    {    
        ft_free_ptr_array(sp_line);
        return (1);
    }
    ft_free_ptr_array(sp_line);
    return (0);
}
