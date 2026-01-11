#include "../miniRT.h"

static void	pixel_put(t_img *img, int x, int y, int color)
{
	char	*dst;

	dst = img->pixel + (y * img->line_len + x * (img->bp / 8));
	*(unsigned int *) dst = color;
}


static int  valid_rgb(int  r , int  g,int b)
{
    if (r < 0)
        r = 0;
    if (r > 255)
        r = 255;
    if (g < 0)
        g = 0;
    if (g > 255)
        g = 255;
    if (b < 0)
        b = 0;
    if (b > 255)
        b = 255;
    return(r <<  16 | g << 8 | b);
}

static void ft_pixl(int x, int y, t_mlx *mx, t_info *info)
{
    t_ray ray;
    float t_sp, t_cy, t_pl, t_min;
    t_color object_color;
    int in_shadow;

    ray = send_ray(x, y, *info);
    t_min = INFINITY;
    mx->color = 0x000000;

    int i = 0;
    while (i < info->nb_sp)
    {
         t_sp = sphere(info->sp[i], ray);
        if (t_sp > 0 && t_sp < t_min)
        { 
            t_min = t_sp;
            object_color = info->sp[i].color; 
        }
        i++;
    }
    i = 0;
    while (i < info->nb_cy)
    {
        t_cy = check_cy_inters(&info->cy[i], ray);
        if (t_cy > 0 && t_cy < t_min) 
        { 
            t_min = t_cy;
            object_color = info->cy[i].color;
        }
        i++;
    }
    i = 0;
    while (i < info->nb_pl)
    {
        t_pl = plan(info->pl[i], ray);
        if (t_pl > 0 && t_pl < t_min)
        {
            t_min = t_pl;
            object_color = info->pl[i].color;
        }
        i++;
    }

    if (t_min != INFINITY)
    {
        object_color = shdow(ray,t_min, info, object_color);
        mx->color = valid_rgb(object_color.r, object_color.g, object_color.b);
    }

    pixel_put(&mx->img, x, y, mx->color);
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
	mlx_put_image_to_window(mx->mlx_c, mx->mlx_w, mx->img.imgs, 0, 0);
}
