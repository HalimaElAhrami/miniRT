/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pars.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lasoubai <lasoubai@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 07:57:51 by lasoubai          #+#    #+#             */
/*   Updated: 2026/01/06 10:28:20 by lasoubai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../miniRT.h"

// fct to red lines
// check if the is a defr  name object that forbiden
//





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
    // i = 0;
    // while (sp_line[i])
    //     {
    //         printf("%s,,,\n",sp_line[i]);
    //         i++;
    //     }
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
        if (check_store_sp(sp_line,scene_inf))
            return (1);
    }
   else if (sp_line[i][0] == 'p' && sp_line[i][1] == 'l' )
    {
        if (check_store_pl(sp_line,scene_inf))
            return (1);
    }
    else if (sp_line[i][0] == 'c' && sp_line[i][1] == 'y' )
    { printf("hello============\n");
        if (check_store_cy(sp_line,scene_inf))
            return (1);
    }
    return (0);
}
