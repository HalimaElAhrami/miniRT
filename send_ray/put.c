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
    float t_min;
    t_color object_color;
    int in_shadow;
    int col;
    t_vect normal;
    t_vect vect;
    
    ray = send_ray(x, y, info);
    t_min = INFINITY;
    mx->color = 0x000000;
    t_sp* sp = info->sp;
    while (sp)
    {
        sp->t = sphere(*sp, ray);
        if (sp->t > 0 && sp->t < t_min)
        { 
            t_min = sp->t ;
            vect = RayEquation(ray.origine, ray.direct, t_min);
            normal = get_sphere_normal(*sp, vect);
            object_color = sp->color;
        }
        sp = sp->next;
    }
    t_cy *cy = info->cy;
    while (cy)
    {
        cy->t = check_cy_inters(cy, ray);
        if (cy->t  > 0 && cy->t  < t_min) 
        { 
            t_min = cy->t ;
             vect = RayEquation(ray.origine, ray.direct, t_min);
            normal = get_cylinder_normal(*cy, vect);
            object_color = cy->color;
        }
      cy = cy->next;
    }
  t_pl *pl= info->pl;
    while (pl)
    {
       pl->t = plan(*pl ,ray);
        if (pl->t > 0 && pl->t < t_min)
        {
            t_min = pl->t;
            normal = get_plane_normal(*pl,ray);
            object_color = pl->color;
        }
               pl = pl->next;
    } 
    if (t_min!= INFINITY && t_min > 0)
    {
        object_color = shdow(ray,t_min ,info, object_color,normal);
        mx->color = valid_rgb(object_color.r, object_color.g, object_color.b);
    }
    pixel_put(&mx->img, x, y,mx->color);
}

void	ft_put(t_mlx *mx, t_info *info)
{
	int	x;
	int	y;

	x = 0;
	while (x < W)
	{
		y = 0;
		while (y < H)
		{
			ft_pixl(x, y, mx, info);
			y++;
		}
		x++;
	}
	mlx_put_image_to_window(mx->mlx_c, mx->mlx_w, mx->img.imgs, 0, 0);
}
