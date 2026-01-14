/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lasoubai <lasoubai@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 20:34:16 by lasoubai          #+#    #+#             */
/*   Updated: 2026/01/13 21:27:05 by lasoubai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../miniRT.h"

// creat new file for less fct
// what i need to handl in atof
// red line in atof
float ft_atof(char *str)
{
    int				i;
	int				sign;
	unsigned long	f;
    float   b;

	f = 0;
	sign = 1;
	i = 0;
    b = 0;
	while (str[i] == 32 || (str[i] <= 13 && str[i] >= 9))
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = sign * -1;
		i++;
	}
	while (str[i] <= '9' && str[i] >= '0')
	{
		f = f * 10 + str[i] - 48;
		// if (f >= LONG_MAX && sign == 1)
		// 	return (-1);
		// if (f > LONG_MAX && sign == -1)
		// 	return (0);
		i++;
	}
    if (str[i] == '.')
    { 
        while(str[i])
            i++;
        i--;
        while(str[i] <= '9' && str[i] >= '0')
        {
            b = b * 0.1 + (str[i] - 48);
            if (str[i - 1] == '.')
            {
                b = b * 0.1;
                break;
            }    
            i--;
        }
    }
	return ((b + f) * sign);
}

int check_file_name(char *str)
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
void store_info_sp(t_sp *sp,char **sp_coord,char **sp_color)
{
	sp->center.x = ft_atof(sp_coord[0]);
    sp->center.y = ft_atof(sp_coord[1]);
    sp->center.z = ft_atof(sp_coord[2]);
    sp->color.r = ft_atof(sp_color[0]);
    sp->color.g = ft_atof(sp_color[1]);
    sp->color.b = ft_atof(sp_color[2]);
}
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
void  store_pl_info(t_pl *pl,char **sp_coord,char **sp_nrml_v,char **sp_color)
{
	pl->posit.x = ft_atof(sp_coord[0]);
    pl->posit.y = ft_atof(sp_coord[1]);
    pl->posit.z = ft_atof(sp_coord[2]);
    pl->normal_v.x = ft_atof(sp_nrml_v[0]);
    pl->normal_v.y = ft_atof(sp_nrml_v[1]);
    pl->normal_v.z = ft_atof(sp_nrml_v[2]);
    pl->color.r = ft_atof(sp_color[0]);
    pl->color.g = ft_atof(sp_color[1]);
    pl->color.b = ft_atof(sp_color[2]);
}

void    store_cy_info(t_cy *cy,char **sp_coord,char **sp_nrml_v,char **sp_color)
{
	cy->center.x = ft_atof(sp_coord[0]);
    cy->center.y = ft_atof(sp_coord[1]);
    cy->center.z = ft_atof(sp_coord[2]);
    cy->axis_v.x = ft_atof(sp_nrml_v[0]);
    cy->axis_v.y = ft_atof(sp_nrml_v[1]);
    cy->axis_v.z = ft_atof(sp_nrml_v[2]);
    cy->color.r = ft_atof(sp_color[0]);
    cy->color.g = ft_atof(sp_color[1]);
    cy->color.b = ft_atof(sp_color[2]);
}

int check_num(char *str)
{
	int i;//check the implementation
	
	i = 0;
	while (str[i])
	{
		// if ((str[i] == '.' && str[i + 1] == '.')
		// || (i > 0 && !ft_isdigit(str[i])) && str[i] != '\n') //&& (!str[i + 1] || str[i + 1] == '.')
		// 	return (1);
		 if (ft_isdigit(str[i]) || str[i] == '.' || str[i] == '\n' 
		|| str[0] == '-')
			i++;
		else 
			return (1);
	}
	return (0);
}

int check_nb_arg(char **line, int m)
{ 
	int i;

	i = 0;
	while (line[i])
        i++;
    if (i != m)
        return (1);
	return (0);
}
int  check_color(float r, float g, float b)
{
	 if (r > 255 || r < 0 || g > 255 || g < 0
    || b > 255 || b < 0)
        return (1);
	return (0);
}
int check_coord(float x, float y, float z)
{
	 if (x < -1.0 || x > 1.0 || y < -1.0 || y > 1.0
    || z < -1.0 || z > 1.0)
        return (1);
	return (0);
}

t_sp *new_sp_node(t_sp sp_)
{
	t_sp* sp;
	sp = malloc(sizeof(t_sp));
	if (!sp)
		return (NULL);
	*sp = sp_; 
	sp->next = NULL;
	return(sp);
}
t_cy *new_cy_node(t_cy cy_)
{
	t_cy* cy;
	cy = malloc(sizeof(t_cy));
	if (!cy)
		return (NULL);
	*cy = cy_;
	cy->next = NULL;
	return(cy);
}
t_pl *new_pl_node(t_pl pl_)
{
	t_pl* pl;
	pl = malloc(sizeof(t_pl));
	if (!pl)
		return (NULL);
	*pl = pl_;
	pl->next = NULL;
	return(pl);
}
// t_sp *add_back(t_sp *sp_new,t_sp* sp)
// {
// 	t_sp *tmp;
	
// 	if (!sp)
// 		return(sp_new);
// 	tmp = sp;
// 	while(sp->next)
// 		sp = sp->next;
// 	sp->next = sp_new;
// 	sp = tmp;
// 	return(sp);
// }
