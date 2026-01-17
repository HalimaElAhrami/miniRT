/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_file.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lasoubai <lasoubai@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 14:50:15 by lasoubai          #+#    #+#             */
/*   Updated: 2026/01/17 13:46:53 by lasoubai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../miniRT.h"

static int check_file_name(char *str)
{
	char *name;
	char *ext;

	if (ft_strchr(str,'/'))
	{
		name = ft_strchr(str,'/') + 1;
		if (!name)
			return (1);
	}
	ext = ft_strchr(name,'.');
	if (!ext)
		return (1);
	if (name[0] == '.' && name[1] == 'r' && name[2] == 't')
		return (1);
	if (ext[1] == 'r' && ext[2] == 't' && !ext[3])
		return(0);
	else 
		return (1);
	return (0);	
}
static int ft_read(int fd, t_info **scene_info)
{
    char *line;
    
    line = get_next_line(fd);
    while (line)
    {
        if (line)
        {
            if (pars(line, scene_info))
            {
                printf ("invalid file\n");
                free(line);
                return (1);
            }
        }
        free (line);
        line = get_next_line(fd);
    }
    return (0);
}

int read_file(char *file,t_info **scene_info)
{
    int fd;
  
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
    if (ft_read(fd, scene_info))
    {
        close(fd);
		ft_free_info(scene_info);
        return(1);
    }
   return (0);
}


