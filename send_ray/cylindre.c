/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylindre.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lasoubai <lasoubai@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 21:58:28 by lasoubai          #+#    #+#             */
/*   Updated: 2026/01/19 06:44:29 by lasoubai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../miniRT.h"

static void	int_it(t_init *v)
{
	v->a = 0.0;
	v->b = 0.0;
	v->c = 0.0;
	v->delta = 0.0;
	v->t1 = 0.0;
	v->t2 = 0.0;
	v->t = 0.0;
	v->h = 0.0;
}
float cap_inters(t_cy cy, t_ray ray)
{
	float t;
	float dnmtr;
	t_vect plan;
	t_vect hit;
	float dst;

	dnmtr = dot(ray.direct,cy.axis_v);
	if(fabsf(dnmtr) < 0.0001)
		return(-1);
	plan = sub_vect(cy.cap_centr,ray.origine); 
	t = dot(plan,cy.axis_v) / dnmtr;
	if (t < 0.001)
		return (-1);
	hit = ray_equation(ray.origine,ray.direct,t);
	hit = sub_vect(hit,cy.cap_centr);//distance cap center nd hit point
	t_vect prjc = scalar(cy.axis_v,dot(hit,cy.axis_v));
	t_vect hit_perp = sub_vect(hit,prjc);
	dst = magnaitude(hit_perp);
	if (dst <= cy.ray)
		return(t);
	return (-1);
}
float	check_cy_inters(t_cy *cy, t_ray ray)
{
	t_vect	oc;
	t_init	v;
	float t_top;
	float t_bottm;
	t_vect cap_centr;
	float t_min;

	t_min = -1;
	int_it(&v);
	cy->axis_v = normalization(cy->axis_v);
	oc = sub_vect(ray.origine, cy->center);
	v.a = 1.0f - powf(dot(ray.direct, cy->axis_v), 2.0f);
	v.b = 2.0f * (dot(ray.direct, oc) - dot(ray.direct, cy->axis_v) * dot(oc,
				cy->axis_v));
	v.c = dot(oc, oc) - powf(dot(oc, cy->axis_v), 2.0f) - powf(cy->ray, 2.0f);
	v.delta = v.b * v.b - 4 * v.a * v.c;
	// if (v.delta < 0)
	// 	return (-1);
	if (v.delta > 0)
	{
		v.t1 = (-v.b - sqrtf(v.delta)) / (2 * v.a);
		v.t2 = (-v.b + sqrtf(v.delta)) / (2 * v.a);
		v.t = v.t1;
		if (v.t <= 0.001 || (v.t2 > 0.001 && v.t2 < v.t))
			v.t = v.t2;
	}
	
	// if (v.t <= 0.0001)
	// 	return (-1);
	v.h = dot(sub_vect(add_vect(ray.origine, scalar(ray.direct, v.t)),
				cy->center), cy->axis_v);
	if (v.h < -cy->height / 2 || v.h > cy->height / 2)
		v.t = -1;
	cy->cap_centr = add_vect(cy->center,scalar(cy->axis_v,cy->height /2.0));
	t_top = cap_inters(*cy,ray);
	cy->cap_centr = add_vect(cy->center,scalar(cy->axis_v,-cy->height /2.0));
	t_bottm = cap_inters(*cy,ray);
		if(v.t > 0.001)
			t_min = v.t;
		if (t_top > 0.001 && (t_min < 0 || t_top < t_min))
			t_min = t_top;
		if (t_bottm > 0.001 && (t_min < 0 || t_bottm < t_min))
			t_min = t_bottm;
	return (t_min);
}
