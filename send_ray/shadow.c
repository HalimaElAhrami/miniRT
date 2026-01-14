#include "../miniRT.h"
// int check_shadow(t_info *info, t_vect hit_point)
// {
//     t_ray shadow_ray;
//     float t;
//     t_vect light_dir;

//     light_dir = sub_vect(info->light.posit, hit_point);
//     shadow_ray.origine = add_vect(hit_point, scalar(normalization(light_dir), 0.001));
//     shadow_ray.direct = normalization(light_dir);

//     float light_distance = magnaitude(light_dir);
    
//     t_sp* sp = info->sp;
//     while (sp)
//     {
//         t = sphere(*sp, shadow_ray);
//         if (t > 0 && t < light_distance)
//             return 1;
//             sp->next;
//     }
//     t_cy *cy = info->cy;
//     while (cy)
//     {
//         t = check_cy_inters(cy, shadow_ray);
//         if (t > 0 && t < light_distance)
//             return 1;
//         cy->next;
//     }

//     t_pl *pl= info->pl;
//     while (pl)
//     {
//         t = plan(*pl, shadow_ray);
//         if (t > 0 && t < light_distance)
//             return 1;
//         pl->next;
//     }
//     return 0;
// }
t_ray	create_shadow_ray(t_vect hit_point, t_vect light_pos)
{
	t_ray	ray;
	t_vect	dir;

	dir = sub_vect(light_pos, hit_point);
	ray.origine = add_vect(hit_point,
			scalar(normalization(dir), 0.001f));
	ray.direct = normalization(dir);
	return (ray);
}
int	shadow_sphere(t_sp *sp, t_ray ray, float light_dist)
{
	float	t;

	while (sp)
	{
		t = sphere(*sp, ray);
		if (t > 0 && t < light_dist)
			return (1);
		sp = sp->next;
	}
	return (0);
}
int	shadow_cylinder(t_cy *cy, t_ray ray, float light_dist)
{
	float	t;

	while (cy)
	{
		t = check_cy_inters(cy, ray);
		if (t > 0 && t < light_dist)
			return (1);
		cy = cy->next;
	}
	return (0);
}
int	shadow_plane(t_pl *pl, t_ray ray, float light_dist)
{
	float	t;

	while (pl)
	{
		t = plan(*pl, ray);
		if (t > 0 && t < light_dist)
			return (1);
		pl = pl->next;
	}
	return (0);
}
int	check_shadow(t_info *info, t_vect hit_point)
{
	t_vect	light_dir;
	t_ray	shadow_ray;
	float	light_dist;

	light_dir = sub_vect(info->light.posit, hit_point);
	light_dist = magnaitude(light_dir);
	shadow_ray = create_shadow_ray(hit_point, info->light.posit);
	if (shadow_sphere(info->sp, shadow_ray, light_dist))
		return (1);
	if (shadow_cylinder(info->cy, shadow_ray, light_dist))
		return (1);
	if (shadow_plane(info->pl, shadow_ray, light_dist))
		return (1);
	return (0);
}

t_color	shdow(t_ray ray, float t_min, t_info *info, t_color color)
{
	t_vect	hit_point;
	float	light;

	hit_point = add_vect(ray.origine, scalar(ray.direct, t_min));
	if (check_shadow(info, hit_point))
		light = 0.25f;
	else
		light = info->light.ratio;
	color.r = color.r * light
		+ info->Ambient.color.r * info->Ambient.ratio;
	color.g = color.g * light
		+ info->Ambient.color.g * info->Ambient.ratio;
	color.b = color.b * light
		+ info->Ambient.color.b * info->Ambient.ratio;
	return (color);
}





// t_color shdow(t_ray ray, int t_min, t_info *info, t_color object_color)
// {
//     t_vect hit_point;
//     int in_shadow;

//     hit_point = add_vect(ray.origine, scalar(ray.direct, t_min));

//     // call check_shadow with info and light position
//     in_shadow = check_shadow(info, hit_point);

//     float light_intensity = in_shadow ? 0.1 : info->light.ratio;

//     object_color.r = object_color.r * light_intensity + info->Ambient.color.r * info->Ambient.ratio;
//     object_color.g = object_color.g * light_intensity + info->Ambient.color.g * info->Ambient.ratio;
//     object_color.b = object_color.b * light_intensity + info->Ambient.color.b * info->Ambient.ratio;

//     return (object_color);
// }
