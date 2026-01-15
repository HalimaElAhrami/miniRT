#include "../miniRT.h"

static void    hit_sphere(t_sp *sp, t_ray ray, t_hit *hit)
{
    t_vect p;

    while (sp)
    {
        if ((sp->t = sphere(*sp, ray)) > 0 && sp->t < hit->t)
        {
            hit->t = sp->t;
            p = RayEquation(ray.origine, ray.direct, hit->t);
            hit->normal = get_sphere_normal(*sp, p);
            hit->color = sp->color;
        }
        sp = sp->next;
    }
}

static void    hit_cylinder(t_cy *cy, t_ray ray, t_hit *hit)
{
    t_vect p;

    while (cy)
    {
        if ((cy->t = check_cy_inters(cy, ray)) > 0 && cy->t < hit->t)
        {
            hit->t = cy->t;
            p = RayEquation(ray.origine, ray.direct, hit->t);
            hit->normal = get_cylinder_normal(*cy, p);
            hit->color = cy->color;
        }
        cy = cy->next;
    }
}

static void    hit_plane(t_pl *pl, t_ray ray, t_hit *hit)
{
    while (pl)
    {
        if ((pl->t = plan(*pl, ray)) > 0 && pl->t < hit->t)
        {
            hit->t = pl->t;
            hit->normal = get_plane_normal(*pl, ray);
            hit->color = pl->color;
        }
        pl = pl->next;
    }
}

void    check_objects(t_info *info, t_ray ray, t_hit *hit)
{
    hit_sphere(info->sp, ray, hit);
    hit_cylinder(info->cy, ray, hit);
    hit_plane(info->pl, ray, hit);
}
