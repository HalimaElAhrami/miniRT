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

int  valid_rgb(int  r , int  g,int b)
{
    return(r <<  16 | g << 8 | b);
}

// void ft_pixl(int x, int y, t_mlx *mx, t_info *scene_info)
// {


//      t_ray ray;
//     t_color *color;

//     ray = send_ray(x, y, *scene_info);
//     ray.t = sphere(scene_info->sp, ray);  // حسبنا t

//     if (ray.t > 0)
//     {
//         scene_info->sp.rayt = ray;

//         color = sphereligth(scene_info->sp,
//                             scene_info->light,
//                             scene_info->Ambient);

//         int r = color->r * 255;
//         int g = color->g * 255;
//         int b = color->b * 255;

//         if (r > 255) r = 255;
//         if (g > 255) g = 255;
//         if (b > 255) b = 255;

//         int mlx_color = valid_rgb(r, g, b);
//         mlx_pixel_put(mx->mlx_c, mx->mlx_w, x, y, mlx_color);

//         free(color);
//     }
    // t_ray ray;
    // t_color *color;
    // // float t;
    // float  t_sp;
    // float  t_cy;
    // float t_pl;

    // ray = send_ray(x, y, *scene_info);
    // scene_info->sp.rayt.t = sphere(scene_info->sp, ray);
    // t_cy = check_cy_inters(&scene_info->cy,ray);
    // t_pl =  plan(scene_info->pl, ray);
    // if (scene_info->sp.rayt.t > 0)
    // {
    //     scene_info->sp.rayt = ray;
    //     color = sphereligth(scene_info->sp, scene_info->light, scene_info->Ambient);
    //     int r = color->r * 255;
    //     int g = color->g * 255;
    //     int b = color->b * 255;

    //     if (r > 255) r = 255;
    //     if (g > 255) g = 255;
    //     if (b > 255) b = 255;

    //     int mlx_color = valid_rgb(r, g, b);
    //     mlx_pixel_put(mx->mlx_c, mx->mlx_w, x, y, mlx_color);
    // }

    
    // int col = 0x000000;

    // if (t_sp > 0)
    //     col = valid_rgb(color->r,color->g,color->b);        // sphere
    // if (t_cy > 0 && (t_sp <= 0 || t_cy < t_sp))
    //     col = 0x00FF00;        // cylinder
    // if (t_pl > 0 && (t_sp <= 0 || t_pl < t_sp) && (t_cy <= 0 || t_pl < t_cy))
    //     col = 0x0000FF;        // plane
    // mlx_pixel_put(mx->mlx_c, mx->mlx_w, x, y, col);
// }



void ft_pixl(int x, int y, t_mlx *mx, t_info *scene_info)
{
    t_ray ray;
    t_color *color = NULL;
    float t_sp, t_cy, t_pl;
    int r, g, b;
    int final_color = 0x000000; // default black

    // send ray from camera through pixel
    ray = send_ray(x, y, *scene_info);

    // intersect with objects
    t_sp = sphere(scene_info->sp, ray);
    t_cy = check_cy_inters(&scene_info->cy, ray);
    t_pl = plan(scene_info->pl, ray);

    // Sphere is closest
    if (t_sp > 0 && (t_sp <= t_cy || t_cy <= 0) && (t_sp <= t_pl || t_pl <= 0))
    {
        scene_info->sp.rayt = ray;
        color = sphereligth(scene_info->sp, scene_info->light, scene_info->Ambient);
    }
    // Cylinder is closest
    else if (t_cy > 0 && (t_cy < t_sp || t_sp <= 0) && (t_cy <= t_pl || t_pl <= 0))
    {
        // color = cyl_light(&scene_info->cy, ray, scene_info->light, scene_info->Ambient);
    }
    // Plane is closest
    else if (t_pl > 0 && (t_pl < t_sp || t_sp <= 0) && (t_pl < t_cy || t_cy <= 0))
    {
        // color = plane_light(scene_info->pl, ray, scene_info->light, scene_info->Ambient);
    }

    if (color)
    {
        // convert 0..1 -> 0..255
        // r = (int)(color->r * 255);
        // g = (int)(color->g * 255);
        // b = (int)(color->b * 255);

        // if (r > 255) r = 255;
        // if (g > 255) g = 255;
        // if (b > 255) b = 255;

        // final_color = valid_rgb(r, g, b);
        final_color = 0x00FF00;
        free(color);
    }

    mlx_pixel_put(mx->mlx_c, mx->mlx_w, x, y, final_color);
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
