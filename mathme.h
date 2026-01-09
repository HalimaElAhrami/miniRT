#ifndef MATHME_H
#define MATHME_H

#include <unistd.h>
#include <math.h>
#include <stdlib.h>


//  change int to float
// typedef struct s_vect{
// 	float x;
// 	float y;
// 	float z;
// } t_vect;

// typedef struct s_point{
// 	int x;
// 	int y;
// 	int z;
// } t_point;

// typedef struct s_color{
// 	float r;
// 	float g;
// 	float b;
// } t_color;

// typedef struct s_spher{
// 	t_vect	*o;
// 	float	r;
// 	t_color *col;
// } t_spher;

// typedef struct s_light{
// 	t_vect *l;
// 	t_color *col;
// } t_light;

// typedef struct s_ambient{
// 	float ratio;
// 	t_color *col;
// } t_ambient;

// typedef struct s_plan{

// 	t_vect *poit;
// 	t_vect *norm;
// 	t_color *col;
// } t_plan;

// typedef struct s_shape{
// 	t_spher *s;
// 	t_plan *pl;
// } t_shape;

t_vect	*add_vect(t_vect *v1,t_vect *v2);
t_vect	*sub_vect(t_vect *v1,t_vect *v2);
t_vect	*scalar(t_vect *v, int k);
t_vect	*normalization(t_vect *v);
t_vect	*cross(t_vect *v, t_vect *w);
int	magnaitude(t_vect *v);
int	dot(t_vect *v, t_vect *w);


#endif