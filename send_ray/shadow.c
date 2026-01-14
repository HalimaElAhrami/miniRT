#include "../miniRT.h"
int check_shadow(t_info *info, t_vect hit_point)
{
    t_ray shadow_ray;
    float t;
    t_vect light_dir;

    // use info->light.posit directly
    light_dir = sub_vect(info->light.posit, hit_point);
    shadow_ray.origine = add_vect(hit_point, scalar(normalization(light_dir), 0.001));
    shadow_ray.direct = normalization(light_dir);

    float light_distance = magnaitude(light_dir);

    int i = 0;
    while (i < info->nb_sp)
    {
        t = sphere(info->sp[i], shadow_ray);
        if (t > 0 && t < light_distance)
            return 1;
        i++;
    }

    i = 0;
    while (i < info->nb_cy)
    {
        t = check_cy_inters(&info->cy[i], shadow_ray);
        if (t > 0 && t < light_distance)
            return 1;
        i++;
    }

    i = 0;
    while (i < info->nb_pl)
    {
        t = plan(info->pl[i], shadow_ray);
        if (t > 0 && t < light_distance)
            return 1;
        i++;
    }

    return 0;
}



t_color shdow(t_ray ray, int t_min, t_info *info, t_color object_color)
{
    t_vect hit_point;
    int in_shadow;

    hit_point = add_vect(ray.origine, scalar(ray.direct, t_min));

    // call check_shadow with info and light position
    in_shadow = check_shadow(info, hit_point);

    float light_intensity = in_shadow ? 0.2 : info->light.ratio;

    object_color.r = object_color.r * light_intensity + info->Ambient.color.r * info->Ambient.ratio;
    object_color.g = object_color.g * light_intensity + info->Ambient.color.g * info->Ambient.ratio;
    object_color.b = object_color.b * light_intensity + info->Ambient.color.b * info->Ambient.ratio;

    return (object_color);
}
