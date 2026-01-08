






#ifndef MA_H
#define MA_H


#include <unistd.h>
#include <math.h>
#include <stdlib.h>


//  change int to float
typedef struct s_vect{
	float x;
	float y;
	float z;
} t_vect;

// typedef struct s_point{
// 	int x;
// 	int y;
// 	int z;
// } t_point;

// t_vect	*add_vect(t_vect *v1,t_vect *v2);
// t_vect	*sub_vect(t_vect *v1,t_vect *v2);
// t_vect	*scalar(t_vect *v, int k);
// t_vect	*normalization(t_vect *v);
// t_vect	*cross(t_vect *v, t_vect *w);
// float	magnaitude(t_vect *v);
// float	dot(t_vect *v, t_vect *w);

t_vect	add_vect(t_vect v1,t_vect v2);
t_vect	sub_vect(t_vect v1,t_vect v2);
t_vect	scalar(t_vect v, float k);
t_vect	normalization(t_vect v);
t_vect	cross(t_vect v, t_vect w);
float	magnaitude(t_vect v);
float	dot(t_vect v, t_vect w);
#endif