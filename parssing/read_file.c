/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_file.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lasoubai <lasoubai@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 14:50:15 by lasoubai          #+#    #+#             */
/*   Updated: 2026/01/13 21:26:13 by lasoubai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../miniRT.h"

int read_file(char *file,t_info **scene_info)
{
    int fd;
    char *line;
    int i_obj[3];

    // i_obj[0] = 0;
    // i_obj[1] = 0;
    // i_obj[2] = 0;
  
    (*scene_info)->sp = NULL;
    (*scene_info)->pl = NULL;
    (*scene_info)->cy = NULL;
    
    if(check_file_name(file))
    {
         printf ("invalid name of file\n");
        return(1);
    }
    fd = open(file,O_RDONLY);
    if (fd == -1)
    {
        printf ("failed open file\n");
        return (1);
    }
    line = get_next_line(fd);
    while (line)
    {
        if (line)
        {
          
            if (pars(line, scene_info, i_obj))
            {
                printf ("invalid file\n");
                    return (1);
            }
        }
        free (line);
        line = get_next_line(fd);
    }
   return (0);
}

