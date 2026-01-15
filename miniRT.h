/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   miniRT.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lasoubai <lasoubai@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 07:35:24 by lasoubai          #+#    #+#             */
/*   Updated: 2026/01/15 00:52:31 by lasoubai         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */



#ifndef MINIRT_H
#define MINIRT_H

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include "gnl/get_next_line.h"////////////////////
#include "./libft/libft.h"/////////////
// #include "send_ray/ma.h"///////////
#include "mlx.h"
#include "./minilibx-linux/mlx.h"
#include <stdlib.h>
#include<math.h>

// #define PI 3.14
#define H 500
#define W 500


typedef struct s_img{
	void	*imgs;
	void	*pixel;
	int		bp;
	int		line_len;
	int		endian;
} t_img;

typedef struct s_vect{
	float x;
	float y;
	float z;
} t_vect;

typedef struct s_point{
	int x;
	int y;
	int z;
} t_point;

typedef struct s_color
{
    int r;
    int g;
    int b;
}t_color;

typedef struct s_coord
{
    t_vect right;
    t_vect up;
    t_vect forward;    
    
}t_coord;

typedef struct s_ray
{
    t_vect direct;
    t_vect origine;
    float t;
}t_ray;

typedef struct s_ambient
{
    float ratio;
    t_color color;
}t_ambient;

typedef struct s_camera
{
    t_vect posit;
    t_vect forward;
    int h;
    int w;
    float  Fov;
}t_camera;

typedef struct s_light
{
    t_vect posit;
    t_vect forward;
    float ratio;
    t_color color;
}t_light;

// typedef struct s_ligt{
// 	t_vect l;
// 	// t_color *col;
// } t_ligt;

typedef struct s_sp
{
    t_vect center;
    float ray;
    float t;
    t_color color;
    struct s_sp *next;
}t_sp;

typedef struct s_pl
{
    t_vect posit;
    t_vect normal_v;
    t_color color;
    float t;
    struct s_pl *next; 
}t_pl;

typedef struct s_cy
{
    t_vect center;
    t_vect axis_v;
    t_color color;
    float ray;// d/ 2
    float t;
    float height;
    struct s_cy *next;
}t_cy;

typedef struct s_info
{
    t_ambient  Ambient;
    t_camera camera;
    t_light light;
    int nb_sp;
    int nb_cy;
    int nb_pl;
    t_sp *sp;
    t_pl *pl;
    t_cy *cy;
}t_info;

typedef struct s_mlx{
    t_info  *info;
    char	*name;
	void	*mlx_c;
	void	*mlx_w;
    int		color;
    t_img	img;
}	t_mlx;

typedef struct s_hit  
{
    float   t;
    t_vect  normal;
    t_color color;
}   t_hit;

typedef struct s_fcolor
{
    float r;
    float g;
    float b;
}   t_fcolor;

typedef  struct  init
{
	float	a;
	float	b;
	float	c;
	float	delta;
	float	t1;
	float	t2;
	float	t;
	float	h;

}t_init;
// creat new header for object


//  ************ parssing ************

int check_store_A(char **sp_line, t_info **scene_inf);
int check_stor_c(char **sp_line, t_info **scene_inf);
int check_store_l(char **sp_line, t_info **scene_inf);
int pars(char *line , t_info **scene_inf, int *i_obj);
int read_file(char *file,t_info **scene_info);
int check_store_sp(char **sp_line, t_info **scene_inf);
int check_store_pl(char **sp_line, t_info **scene_inf);
int check_store_cy(char **sp_line, t_info **scene_inf);
//  ------ parssing utils ------

float ft_atof(char *str);
int check_file_name(char *str);
void store_info_sp(t_sp *sp,char **sp_coord,char **sp_color);
void store_light_info(char **sp_light_p, char **sp_color, t_info **scene_inf);
void store_camera_info(t_info **scene_inf, char **sp_coord, char **sp_n_v);
int check_num(char *str);
int check_nb_arg(char **line, int m);
int  check_color(float r, float g, float b);
int check_coord(float x, float y, float z);
void   store_cy_info(t_cy *cy,char** sp_coord,char **sp_nrml_v,char **sp_color);
void  store_pl_info(t_pl *pl,char **sp_coord,char **sp_nrml_v,char **sp_color);


// ============== send ray =========

t_ray send_ray(float x, float y, t_info *info);
float  check_cy_inters(t_cy *cy,t_ray ray );
// ------------------------------------------------------------------------------------------------------------------

t_vect	add_vect(t_vect v1,t_vect v2);
t_vect	sub_vect(t_vect v1,t_vect v2);
t_vect	scalar(t_vect v, float k);
t_vect	normalization(t_vect v);
t_vect	cross(t_vect v, t_vect w);
float	magnaitude(t_vect v);
float	dot(t_vect v, t_vect w);

void	ft_init(t_mlx *mx);
void    check_objects(t_info *info, t_ray ray, t_hit *hit);
void	ft_put(t_mlx *mx, t_info *scene_info);
void	ft_evant(t_mlx *mx);


t_vect RayEquation(t_vect origin, t_vect dir, float t);
float sphere(t_sp s, t_ray ray);
float plan(t_pl pl, t_ray ray);


int check_shadow(t_info *info, t_vect hit_point,t_vect normal);
t_color shdow(t_ray ray, t_info *info, t_hit hit);
t_vect get_sphere_normal(t_sp sphere, t_vect hit_point);
t_vect get_cylinder_normal(t_cy cylinder, t_vect hit_point);
t_vect get_plane_normal(t_pl plane,t_ray ray);
//=========================== add to parssing

t_sp *new_sp_node(t_sp sp_);
t_pl *new_pl_node(t_pl pl);
t_cy *new_cy_node(t_cy cy);
t_sp *add_back(t_sp *sp_new,t_sp* sp);


#endif