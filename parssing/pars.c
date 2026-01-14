/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pars.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lasoubai <lasoubai@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 07:57:51 by lasoubai          #+#    #+#             */
/*   Updated: 2026/01/13 22:13:59 by lasoubai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../miniRT.h"

// fct to red lines
// check if the is a defr  name object that forbiden
//
static int nb_pars(char *line , t_info **scene_inf)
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
   if (sp_line[i][0] == 's' && sp_line[i][1] == 'p' )
        (*scene_inf)->nb_sp++;
   else if (sp_line[i][0] == 'p' && sp_line[i][1] == 'l' )
        (*scene_inf)->nb_pl++;
    else if (sp_line[i][0] == 'c' && sp_line[i][1] == 'y' )
        (*scene_inf)->nb_cy++;
    return (0);
}

int pars(char *line , t_info **scene_inf, int *i_obj)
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
    // i = 0;
    // while (sp_line[i])
    //     {
    //         printf("%s\n",sp_line[i]);
    //         i++;
    //     }
    // nb_pars(line, scene_inf);
    // (*scene_inf)->sp = malloc(sizeof(t_sp) * (*scene_inf)->nb_sp);
    // (*scene_inf)->cy = malloc(sizeof(t_cy) * (*scene_inf)->nb_cy);
    // (*scene_inf)->pl = malloc(sizeof(t_pl) * (*scene_inf)->nb_pl);//protect malloc
    i = 0;
    if (sp_line[i][0] == 'A' )
    { 
        if (check_store_A(sp_line, scene_inf))
            return (1);
    }
   
     else if (sp_line[i][0] == 'C' )
    {
        if (check_stor_c(sp_line,scene_inf))
            return (1);
    }
     else if (sp_line[i][0] == 'L')
    {
         if (check_store_l(sp_line,scene_inf))
            return (1);
    }
   if (sp_line[i][0] == 's' && sp_line[i][1] == 'p' )
    {
        printf("im in sp\n");

        if (check_store_sp(sp_line,scene_inf))
        {
            printf("invalide sp\n");

            return (1);
        }
            
        // i_obj[0]++;
    }
   else if (sp_line[i][0] == 'p' && sp_line[i][1] == 'l' )
    {
        printf("im in pl\n");

        if (check_store_pl(sp_line,scene_inf))
        {
            printf("invalide pl\n");

             return (1);
        }
           
        // i_obj[1]++;
    }
    else if (sp_line[i][0] == 'c' && sp_line[i][1] == 'y' )
    {
        printf("im in cy\n");
        if (check_store_cy(sp_line,scene_inf))
        {
            printf("invalide cy\n");
             return (1);
        }
           
        i_obj[2]++;
    }
    return (0);
}
