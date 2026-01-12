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
    float t_sp, t_cy, t_pl;
    float t_min[3];
    t_color object_color[3];
    int in_shadow;
    float t;
    t_min[0]= 0;
    t_min[1]= 0;
    t_min[2]= 0;
    


    ray = send_ray(x, y, *info);
    t = INFINITY;
    mx->color = 0x000000;

    int i = 0;
    while (i < info->nb_sp)
    {
        t_sp = sphere(info->sp[i], ray);
        if (t_sp > 0 && t_sp < t)
        { 
            t_min[0] = t_sp;
            object_color[0] = info->sp[i].color; 
        }
        i++;
    }
    i = 0;
    while (i < info->nb_cy)
    {
        t_cy = check_cy_inters(&info->cy[i], ray);
        if (t_cy > 0 && t_cy < t) 
        { 
            t_min[1] = t_cy;
            object_color[1] = info->cy[i].color;
        }
        i++;
    }
    i = 0;
    while (i < info->nb_pl)
    {
        t_pl = plan(info->pl[i], ray);
        if (t_pl > 0 && t_pl < t)
        {
            t_min[2] = t_pl;
            object_color[2] = info->pl[i].color;
        }
        i++;
    }

    if (t_min[1] < t_min[0] && t_min[1] < t_min[2])
    {
          t_min[0] = t_min[1];
          object_color[0] = object_color[1];
    }
      
    else if (t_min[2] < t_min[0] && t_min[2] < t_min[1])
    {
        t_min[0] = t_min[2];
        object_color[0] = object_color[2];

    }
       

    if (t_min[0] != INFINITY)
    {
        
        object_color[0] = shdow(ray,t_min[0], info, object_color[0]);
        mx->color = valid_rgb(object_color[0].r, object_color[0].g, object_color[0].b);
        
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
