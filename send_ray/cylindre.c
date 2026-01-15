/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylindre.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: h-el-ahr <h-el-ahr@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 21:58:28 by lasoubai          #+#    #+#             */
/*   Updated: 2026/01/15 14:50:02 by h-el-ahr         ###   ########.fr       */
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

float	check_cy_inters(t_cy *cy, t_ray ray)
{
	t_vect	oc;
	t_init	v;

	int_it(&v);
	cy->axis_v = normalization(cy->axis_v);
	oc = sub_vect(ray.origine, cy->center);
	v.a = 1.0f - powf(dot(ray.direct, cy->axis_v), 2.0f);
	v.b = 2.0f * (dot(ray.direct, oc) - dot(ray.direct, cy->axis_v) * dot(oc,
				cy->axis_v));
	v.c = dot(oc, oc) - powf(dot(oc, cy->axis_v), 2.0f) - powf(cy->ray, 2.0f);
	v.delta = v.b * v.b - 4 * v.a * v.c;
	if (v.delta < 0)
		return (-1);
	v.t1 = (-v.b - sqrtf(v.delta)) / (2 * v.a);
	v.t2 = (-v.b + sqrtf(v.delta)) / (2 * v.a);
	v.t = v.t1;
	if (v.t <= 0.001 || (v.t2 > 0.001 && v.t2 < v.t))
		v.t = v.t2;
	if (v.t <= 0.0001)
		return (-1);
	v.h = dot(sub_vect(add_vect(ray.origine, scalar(ray.direct, v.t)),
				cy->center), cy->axis_v);
	if (v.h < -cy->height / 2 || v.h > cy->height / 2)
		return (-1);
	return (v.t);
}
