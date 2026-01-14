/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   send_ray.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lasoubai <lasoubai@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/17 11:06:04 by lasoubai          #+#    #+#             */
/*   Updated: 2026/01/14 10:14:00 by lasoubai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../miniRT.h"

// find position of px and py in the view port
// camera coord 
//project px and py in camera coord => send ray
// check inter section
// color the pixel


//////////////////////////////////////////////////////////////

t_vect  find_pxel_in_view_port(float x, float y, t_info *info)
{
    // make the range 0->1
    // make 0 the center [0,1] -> [-1,1]
    t_vect Pixel_to_3d;
    float ratio;
    float half_h;
    
    half_h = tanf((info->camera.Fov / 2 )* (M_PI / 180.0 ));//{Radians} = {Degrees} * (pi} / {180} 
    ratio = (float)W /(float) H;//halima
    x = (x + 0.5) / (float)(W -1);//persentage of x from the width
    y = (y + 0.5) /(float) (H -1);// same """"""""""""
    
    //[a,b] = [0,1] ==> [c,d] = [-1,1] for x ; ==>[c,d] = [1,-1] for y; f(x) = c + (x-a) * (d - c / b - a)
    Pixel_to_3d.x = (x * 2 )- 1;
    Pixel_to_3d.y = 1 -(y * 2);
    Pixel_to_3d.z = 0;//halima

    Pixel_to_3d.x *= ratio * half_h;// ratio*half_h = wisth of port of view
    Pixel_to_3d.y *= half_h;// s is the hight of port ofview
    info->camera.h = 2*half_h;
    info->camera.w = info->camera.h * ratio;
    return(Pixel_to_3d);
}

t_coord find_camera_coord(t_camera camera)
{
    t_coord coord;
    t_vect world_v;
    
    world_v.x = 0;
    world_v.y = 1;
    world_v.z = 0;
    
    coord.forward = normalization(camera.forward); 
    coord.right = cross(coord.forward, world_v);
    // coord.right = cross(world_v, coord.forward);
    if (magnaitude(coord.right) < 0.0001)//0.0001: Protects you from "dirty" computer math that isn't exactly zero.
    {
        world_v.x = 0;
        world_v.y = 0;
        world_v.z = 1;
        coord.right = cross(world_v,coord.forward);
    }
    coord.right = normalization(coord.right);
    coord.up = cross(coord.right,coord.forward);
    // coord.up = cross(coord.forward,coord.right);
    
    coord.up = normalization(coord.up);// caz the result may be not normalize and we want unit vect for direction
    return(coord);
}



t_ray send_ray(float x, float y, t_info *info)
{
    t_ray ray;
    t_vect px_pos;
    t_coord camera_coord;
    printf("hekndv\n");
    px_pos = find_pxel_in_view_port(x,y,info);// return vect to the position in port of view => implemment
    camera_coord = find_camera_coord(info->camera);

    ray.direct = add_vect(add_vect(scalar(camera_coord.right, px_pos.x),scalar(camera_coord.up, px_pos.y)),camera_coord.forward);

    // //Ray_Dir = (Right * Px) + (Up * Py) + Forward
    // ray.direct = add_vect(scalar(camera_coord.right, px_pos.x),scalar(camera_coord.up, px_pos.y)); //check ray direction if it the right implem 
    // //    printf("x ====%f    y === %f     z = %f\n",ray.direct.x,ray.direct.y,ray.direct.z);
    // ray.direct =  add_vect(scalar(camera_coord.forward,px_pos.z),ray.direct );// projection to know the position of the px && py in camera coord (camera view) 
    // //px.cx + py.cy + z && normilize it
    
    
    ray.origine = info->camera.posit;
    
    ray.direct = normalization(ray.direct);
//    printf("x ====%f    y === %f     z = %f\n",ray.direct.x,ray.direct.y,ray.direct.z);
   
    // t = check_cy_inters(&info.cy,ray); // revise the cilindre eq and the implement ==>  re implement to unsur my understanding
//    printf("t ====%f\n",t);
   
    return(ray);
}

// When you calculate a cross product, the computer does many small 
// multiplications and subtractions. Sometimes,
//  a result that should be exactly $0$ actually comes
//  out as 0.00000000000001.If you check if (mag == 0), the computer will say False, 