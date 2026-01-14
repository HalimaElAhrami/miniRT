/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylindre.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lasoubai <lasoubai@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 21:58:28 by lasoubai          #+#    #+#             */
/*   Updated: 2026/01/14 11:26:49 by lasoubai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../miniRT.h"


// a * X^2 + b * X + c = 0
// compute a, b , c
// find delta
// find solution
// int lenth_sq




//re implemment it

// float check_cy_inters(t_cy *cy,t_ray ray )
// {
//   float a;
//   float b;
//   float c;
//   float t;
//   float lenght;
//   float delta;
//   float h;
//   t_vect x;
 


//     a = 1.0 - powf(dot(ray.direct,cy->axis_v),2.0) ;
//     x = sub_vect(ray.origine, cy->center);
//     b = 2.0 * (dot(ray.direct,x)  - (dot(x,cy->axis_v) * dot( ray.direct,cy->axis_v )));
//     lenght = x.x * x.x + x.y * x.y + x.z * x.z;//(o - c) * (o - c)
//     c = lenght - powf(dot(x,cy->axis_v) ,2.0)- (powf(cy->ray,2.0)) ;
//     delta = powf(b,2.0) - (4 * a * c);
   
//     // printf("delta = %f\n",delta);
//     // printf("a= %f\n",a);
//     // printf("b = %f\n",b);
//     // printf("c = %f\n",c);


//    if (delta >= 0)
// 	  {
// 		t = (-b - sqrtf(delta)) / (2 * a);//printf("=====t1 = %f\n",t);
    
// 		if (t > (-b + sqrtf(delta)) / (2 * a) &&  (-b + sqrtf(delta)) / (2 * a) > 0)
//     {
//       t = (-b + sqrtf(delta)) / (2 * a);//printf("=====t2 = %f\n",t);
	
//     } 
// 		h = dot(sub_vect(add_vect(ray.origine, scalar(ray.direct, t)),cy->center),cy->axis_v);
// 	if (h < 0 || h > cy->height)
//     	return (-1);	
// 	 return (t);
// 	  }
//     else 
//         return (-1); 
        
//     // i need direction of ray
//     //origine of the ray
//     // distance t

//     //cylindre
//     // direction of axis 
//     // point in the axis (center of base)
//     // rayon
//     // a point p to test == > we will replace it withe the ray eq
  
// }



float	check_cy_inters(t_cy *cy, t_ray ray)
{
	t_vect	oc;
	float	a;
	float	b;
	float	c;
	float	delta;
	float	t1;
	float	t2;
	float	t;
	float	h;

	cy->axis_v = normalization(cy->axis_v);
	oc = sub_vect(ray.origine, cy->center);
	a = 1.0f - powf(dot(ray.direct, cy->axis_v), 2.0f);
	b = 2.0f * (dot(ray.direct, oc)- dot(ray.direct, cy->axis_v) * dot(oc, cy->axis_v));
	c = dot(oc, oc)- powf(dot(oc, cy->axis_v), 2.0f)- powf(cy->ray, 2.0f);
	delta = b * b - 4 * a * c;
	if (delta < 0)
		return (-1);
	t1 = (-b - sqrtf(delta)) / (2 * a);
	t2 = (-b + sqrtf(delta)) / (2 * a);
	t = t1;
	if (t <= 0.001 || (t2 > 0.001 && t2 < t))
		t = t2;
	if (t <= 0.0001)
		return (-1);
	h = dot(sub_vect(add_vect(ray.origine, scalar(ray.direct, t)),cy->center),cy->axis_v);
	// if (h < 0 || h > cy->height)
    // 	return (-1);
	if (h < -cy->height/2 || h > cy->height/2 )
			return (-1);
	return (t);
}
