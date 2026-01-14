
#include "../miniRT.h"
// c : camera

t_vect RayEquation(t_vect origin, t_vect dir, float t)
{
	t_vect p;

	p = add_vect(origin, scalar(dir, t));
	return (p);
}

float sphere(t_sp s, t_ray ray)//t_ray ray
{
    float t;
    float delta;
    float a;
    float b;
    float ce;
// printf("spher   center=(%f,%f%f), ray = %f\n",s.center.x,s.center.y,s.center.z,s.ray);
    a = dot(ray.direct, ray.direct);
    b = 2 * dot(sub_vect(ray.origine , s.center), ray.direct);
    ce = dot(sub_vect(ray.origine , s.center) ,sub_vect(ray.origine , s.center)) - (s.ray * s.ray);

    delta = (b*b) -(4*a*ce) ;
    // printf ("delta == %f    ",delta);
    if (delta >= 0 )
    {
        t = (-b - sqrtf(delta)) / (2*a);
        if (t > ((-b + sqrtf(delta)) / (2*a))|| t < 0)
            t = (-b + sqrtf(delta)) / (2*a);
        if ( t < 0.001)
            return (-1);
        return (t);
    }
    return (-1);
}

float plan(t_pl pl, t_ray ray)
{
	float t;
    t = 0;
    pl.normal_v = normalization(pl.normal_v);
	if (dot(ray.direct, pl.normal_v) == 0.001)
		return (-1);
	t = dot(sub_vect(pl.posit, ray.origine), pl.normal_v) / dot(ray.direct, pl.normal_v);
	if (t < 0.001)
		return (-1);
	return (t);
}
