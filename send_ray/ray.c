
#include "../miniRT.h"
// c : camera

t_vect RayEquation(t_vect c, t_vect d, int t)
{
	t_vect p;

	// p = malloc(sizeof(t_vect));
	// if (!p)
	// 	return (NULL);
	p = add_vect(c, scalar(d, t));
	return (p);
}

// float sphere(t_sp s, t_ray c)
// {
// 	int t;
// 	int delta;
// 	int a;
// 	int b;
// 	int ce;

// 	a = dot(c.direct, c.direct);
// 	b = 2 * dot(sub_vect(c.origine, s.center), c.direct);
// 	ce = dot(sub_vect(c.origine , s.center), sub_vect(c.origine, s.center)) - s.ray*s.ray;

// 	delta = b*b - 4*a*ce;
// 	if (delta >= 0)
// 	{
// 		t = (-b - sqrt(delta)) / 2*a;
// 		if (t > (-b + sqrt(delta)) / 2*a)
// 			t = (-b + sqrt(delta)) / 2*a;
// 		return (t);
// 	}
// 	return (-1);
// }




float sphere(t_sp s, t_ray ray)//t_ray ray
{
    float t;
    float delta;
    float a;
    float b;
    float ce;

    a = dot(ray.direct, ray.direct);
    b = 2 * dot(sub_vect(ray.origine , s.center), ray.direct);
    ce = dot(sub_vect(ray.origine , s.center) ,sub_vect(ray.origine , s.center)) - s.ray * s.ray;

    delta = b*b - 4*a*ce;
    if (delta >= 0)
    {
        t = (-b - sqrtf(delta)) / 2*a;//sqrtf
        if (t > (-b + sqrtf(delta)) / 2*a)
            t = (-b + sqrtf(delta)) / 2*a;
        return (t);
    }
    return (-1);
}
float plan(t_pl pl, t_ray ray)
{
	int t;

	if (dot(ray.direct, pl.normal_v) == 0)
		return (-1);
	t = dot(sub_vect(pl.posit, ray.origine), pl.normal_v) / dot(ray.direct, pl.normal_v);
	if (t < 0)
		return (-1);
	return (t);
}
