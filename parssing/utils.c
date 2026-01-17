/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lasoubai <lasoubai@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 20:34:16 by lasoubai          #+#    #+#             */
/*   Updated: 2026/01/17 11:20:14 by lasoubai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../miniRT.h"


// what i need to handl in atof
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
