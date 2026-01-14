#include "../miniRT.h"

t_ray	create_shadow_ray(t_vect hit_point, t_vect light_pos,t_vect normal)
{
	t_ray	ray;
	t_vect	dir;

	dir = sub_vect(light_pos, hit_point);
	ray.origine = add_vect(hit_point, scalar(normalization(normal), 0.001));//normal
	ray.direct = normalization(dir);
	return (ray);
}

int	shadow_sphere(t_sp *sp, t_ray ray, float light_dist)
{
	float	t;

	while (sp)
	{
		t = sphere(*sp, ray);
		if (t > 0.001 && t < light_dist)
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
		if (t > 0.001 && t < light_dist)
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
		if (t > 0.001 && t < light_dist)
			return (1);
		pl = pl->next;
	}
	return (0);
}
int	check_shadow(t_info *info, t_vect hit_point,t_vect normal)
{
	t_vect	light_dir;
	t_ray	shadow_ray;
	float	light_dist;

	light_dir = sub_vect(info->light.posit, hit_point);
	light_dist = magnaitude(light_dir);
	shadow_ray = create_shadow_ray(hit_point, info->light.posit,normal);
	if (shadow_sphere(info->sp, shadow_ray, light_dist))
		return (1);
	if (shadow_cylinder(info->cy, shadow_ray, light_dist))
		return (1);
	if (shadow_plane(info->pl, shadow_ray, light_dist))
		return (1);
	return (0);
}


t_vect negate_vect(t_vect v)
{
    t_vect result;
    
    result.x = -v.x;
    result.y = -v.y;
    result.z = -v.z;
    
    return (result);
}
t_vect get_cylinder_normal(t_cy cylinder, t_vect hit_point)
{
    t_vect oc, projection, normal;
    float dot_proj;

	 float half_height;
    
    oc = sub_vect(hit_point, cylinder.center);
    dot_proj = dot(oc, cylinder.axis_v);




    projection = scalar(cylinder.axis_v, dot_proj);
    normal = sub_vect(oc, projection);
    normal = normalization(normal);
    
    return (normal);
}
t_vect get_plane_normal(t_pl plane,t_ray ray)
{

	if (dot(ray.direct, plane.normal_v) > 0)
	{
		
		plane.normal_v = scalar(plane.normal_v, -1.0);
	}
    return (normalization(plane.normal_v));
}
t_vect get_sphere_normal(t_sp sphere, t_vect hit_point)
{
    t_vect normal;
    
    normal = sub_vect(hit_point, sphere.center);
    
    normal = normalization(normal);
    
    return (normal);
}
// t_color	shdow(t_ray ray, float t_min, t_info *info, t_color color)
// {
// 	t_vect	hit_point;
// 	float	light;
// 	 t_vect  light_dir;
// 	hit_point = add_vect(ray.origine, scalar(ray.direct, t_min));
// 	light_dir = sub_vect(info->light.posit, hit_point);
//     light_dist = magnitude(light_dir);
//     light_dir = normalization(light_dir);
// 	if (check_shadow(info, hit_point))
// 		light = 0.2f;
// 	else
// 		light = info->light.ratio;
// 	color.r = color.r * light + info->Ambient.color.r * info->Ambient.ratio;
// 	color.g = color.g * light + info->Ambient.color.g * info->Ambient.ratio;
// 	color.b = color.b * light + info->Ambient.color.b * info->Ambient.ratio;
// 	return (color);
// }

t_color shdow(t_ray ray, float t_min, t_info *info, t_color color, t_vect normal)
{
    t_vect  hit_point;
    t_vect  light_dir;
    float   light_dist;
    float   lambert;
    t_color final_color;
    int     in_shadow;
float final_color_r;
float final_color_g;
float final_color_b;

    hit_point = add_vect(ray.origine, scalar(ray.direct, t_min));//eq r
    

    light_dir = sub_vect(info->light.posit, hit_point);
    light_dir = normalization(light_dir);
    
    lambert = dot(normalization(normal) , light_dir);
    if (lambert < 0)//diffuse intensity
        lambert = 0;  
    in_shadow = check_shadow(info, hit_point,normal);
    if (in_shadow)
	{
		final_color_r = (color.r/255.0) * (info->Ambient.color.r/255.0) * info->Ambient.ratio ;
		final_color_g = (color.g/255.0) * (info->Ambient.color.g/255.0) * info->Ambient.ratio ;
		final_color_b = (color.b/255.0) * (info->Ambient.color.b/255.0) * info->Ambient.ratio ;
	}
	else
	{
		final_color_r = (color.r/255.0) * (info->Ambient.color.r/255.0) * info->Ambient.ratio ;
		final_color_g = (color.g/255.0) * (info->Ambient.color.g/255.0) * info->Ambient.ratio ;
		final_color_b = (color.b/255.0) * (info->Ambient.color.b/255.0) * info->Ambient.ratio ;
		final_color_r += ((color.r/255.0) * (info->light.color.r/255.0) * info->light.ratio )* lambert;
        final_color_g += ((color.g/255.0) * (info->light.color.g/255.0) * info->light.ratio) * lambert;
        final_color_b += ((color.b/255.0) * (info->light.color.b/255.0) * info->light.ratio) * lambert;
	}
		
     
	// final_color.r = color.r * 0.2f + info->Ambient.color.r * info->Ambient.ratio +lambert;
	// final_color.g = color.g * 0.2f + info->Ambient.color.g * info->Ambient.ratio +lambert;
	// final_color.b = color.b * 0.2f + info->Ambient.color.b * info->Ambient.ratio +lambert;
	// if (in_shadow)
	// {
	// 	final_color.r /= color.r * info->Ambient.color.r * info->Ambient.ratio*0.2f;
	// 	final_color.g /= color.g * info->Ambient.color.g * info->Ambient.ratio*0.2f;
	// 	final_color.b /= color.b * info->Ambient.color.b * info->Ambient.ratio*0.2f;
	// }
    // else if (!in_shadow)
    // {
    //     final_color.r += color.r * info->light.color.r * info->light.ratio + lambert;
    //     final_color.g += color.g * info->light.color.g * info->light.ratio + lambert;
    //     final_color.b += color.b * info->light.color.b * info->light.ratio + lambert;
    // }
		final_color.r =(int)(final_color_r*255);
		final_color.g = (int)(final_color_g*255);
		final_color.b = (int)(final_color_b*255);


    return (final_color);
}