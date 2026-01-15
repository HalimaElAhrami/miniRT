#include "../miniRT.h"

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
    return (normalization(plane.normal_v));
}

t_vect get_sphere_normal(t_sp sphere, t_vect hit_point)
{
    t_vect normal;
    
    normal = sub_vect(hit_point, sphere.center);
    normal = normalization(normal);
    return (normal);
}