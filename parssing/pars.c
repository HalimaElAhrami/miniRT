/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pars.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lasoubai <lasoubai@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 07:57:51 by lasoubai          #+#    #+#             */
/*   Updated: 2026/01/18 13:29:58 by lasoubai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../miniRT.h"

int	check_nb_arg(char **line, int m)
{
	int	i;

	i = 0;
	while (line[i])
		i++;
	if (i != m)
		return (1);
	return (0);
}

static int	pars_object(t_info **scene_inf, char **sp_line, int ***flag)
{
	if (sp_line[0][0] == 's' && sp_line[0][1] == 'p')
	{
		if (check_store_sp(sp_line, scene_inf))
			return ((printf("invalide sp\n"), 1));
		(***flag)++;
	}
	else if (sp_line[0][0] == 'p' && sp_line[0][1] == 'l')
	{
		if (check_store_pl(sp_line, scene_inf))
			return ((printf("invalide pl\n"), 1));
		(***flag)++;
	}
	else if (sp_line[0][0] == 'c' && sp_line[0][1] == 'y')
	{
		if (check_store_cy(sp_line, scene_inf))
			return ((printf("invalide cy\n"), 1));
		(***flag)++;
	}
	return (0);
}

static int	pars_paramt(t_info **scene_inf, char **sp_line, int ***flag)
{
	if (sp_line[0][0] == 'A')
	{
		if (check_store_a(sp_line, scene_inf))
			return (1);
		(***flag)++;
	}
	else if (sp_line[0][0] == 'C')
	{
		if (check_stor_c(sp_line, scene_inf))
			return (1);
		(***flag)++;
	}
	else if (sp_line[0][0] == 'L')
	{
		if (check_store_l(sp_line, scene_inf))
			return (1);
		(***flag)++;
	}
	return (0);
}

int	pars(char *line, t_info **scene_inf, int **flag)
{
	char	**sp_line;
	int		i;

	i = 0;
	if (!line)
		return (0);
	if (line[i] == '\0' || line[i] == '\n')
		return (0);
	sp_line = NULL;
	sp_line = ft_split(line, ' ');
	if (!sp_line)
		return (1);
	if (pars_paramt(scene_inf, sp_line, &flag) || pars_object(scene_inf,
			sp_line, &flag))
	{
		ft_free_ptr_array(sp_line);
		return (1);
	}
	ft_free_ptr_array(sp_line);
	return (0);
}
