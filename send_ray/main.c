/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lasoubai <lasoubai@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 07:34:48 by lasoubai          #+#    #+#             */
/*   Updated: 2026/01/06 21:18:47 by lasoubai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../miniRT.h"

typedef struct s_mlx{
	void	*mlx_c;
	void	*mlx_w;
}	t_mlx;

t_info  *init_info(void)
{
    t_info *info;
    info = malloc(sizeof(t_info));
    if (!info)
        return (0);
    return (info);
}

void ft_pixl(int x, int y, t_mlx *mx, t_info *scene_info)
{
    t_ray ray;
    t_color *color;

    ray = send_ray(x, y, *scene_info);
    // color = sphereligth(scene_info->sp,scene_info->sp.center, t_vect *d, scene_info->light, scene_info->Ambient);
    // color = sphereligth(scene_info->sp, &ray.origine, &ray.direct, scene_info->light, scene_info->Ambient);

color = sphereligth(&scene_info->sp,
                     &ray.origine,
                     &ray.direct,
                     &scene_info->light,
                     &scene_info->Ambient);

    int mlx_color = ((int)(color->r * 255) << 16) | ((int)(color->g * 255) << 8)  | ((int)(color->b * 255));

    mlx_pixel_put(mx->mlx_c, mx->mlx_w, x, y, mlx_color);

    ray = send_ray( x,  y,  *scene_info);
    if (ray.t > 0)
        mlx_pixel_put(mx->mlx_c, mx->mlx_w, x, y, 0xFF0000);
    else
        mlx_pixel_put(mx->mlx_c, mx->mlx_w, x, y, 0x000000);
}

void	ft_put(t_mlx *mx, t_info *scene_info)
{
	int	x;
	int	y;

	y = 0;
	while (y < H)
	{
		x = 0;
		while (x < W)
		{
			ft_pixl(x, y, mx, scene_info);
			x++;
		}
		y++;
	}
	// mlx_put_image_to_window(mx->mlx_c, mx->mlx_w, mx->img.imgs, 0, 0);
}

int	ft_close(t_mlx *mx)
{
	mlx_destroy_window(mx->mlx_c, mx->mlx_w);
	mlx_destroy_display(mx->mlx_c);
	free(mx->mlx_c);
	exit (0);
}

static int	ft_key(int key, t_mlx *mx, t_info *scene_info)
{
	if (key == 65307)
		ft_close(mx);
	return (0);
}

void	ft_evant(t_mlx *mx)
{
	mlx_key_hook(mx->mlx_w, ft_key, mx);
	mlx_hook(mx->mlx_w, 17, 0, ft_close, mx);
}

int main (int ac, char **av)
{
    t_info *scene_info;
    t_mlx *mx;
    
    if (ac != 2)
        return -1;
    scene_info = init_info();
    read_file(av[1],&scene_info);

//    printf("ratio = %f,  cy_centter = %f/n",scene_info->Ambient.ratio,scene_info->cy.center.x);
    mx = malloc(sizeof(t_mlx));
    if (mx == NULL)
        return (1);
    mx->mlx_c = mlx_init();
    if (mx->mlx_c == NULL)
        return ((ft_putstr_fd("error\n", 2), 1));
    mx->mlx_w = mlx_new_window(mx->mlx_c, W,H,"miniRT");
    if (mx->mlx_w == NULL)
	{
		mlx_destroy_display(mx->mlx_c);
		free(mx->mlx_c);
		return ((ft_putstr_fd("error\n", 2), 1));
	}
    ft_put(mx, scene_info);
    ft_evant(mx);
    mlx_loop(mx->mlx_c);
    //free info
    return (0);
}
