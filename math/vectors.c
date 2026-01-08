// #include <unistd.h>
// #include <math.h>
#include "../mathme.h"

typedef struct s_vect{
	int x;
	int y;
	int z;
} t_vect;

t_vect *add_vect(t_vect *v1,t_vect *v2)
{
	t_vect *v;

	v = malloc(sizeof(t_vect));
	if (!v)
        return (NULL);
	v->x = v1->x + v2->x;
	v->y = v1->y + v2->y;
	v->z = v1->z + v2->z;
	return (v);
}

t_vect *sub_vect(t_vect *v1,t_vect *v2)
{
	t_vect *v;

    v = malloc(sizeof(t_vect));
	if (!v)
        return (NULL);
	v->x = v1->x - v2->x;
	v->y = v1->y - v2->y;
	v->z = v1->z - v2->z;
	return (v);
}

int magnaitude(t_vect *v)
{
	return (sqrt(v->x * v->x + v->y * v->y + v->z * v->z));//return double must use sqrtf and returne float
}

t_vect *scalar(t_vect *v, int k)
{
	t_vect *w;

	w = malloc(sizeof(t_vect));
	if (!w)
        return (NULL);
	w->x = k*v->x;
	w->y = k*v->y;
	w->z = k*v->z;
	return (w);
}
t_vect *normalization(t_vect *v)
{
	t_vect *u;
	int m;

	u = malloc(sizeof(t_vect));
	if (!u)
        return (NULL);
	m = magnaitude(v);
	u->x = v->x / m;
	u->y = v->y / m;
	u->z = v->z / m;
	return (u);
}
int	dot(t_vect *v, t_vect *w)
{
	int d;

	d = v->x * w->x + v->y * w->y + v->z * w->z;
	return (d);
}
t_vect *cross(t_vect *v, t_vect *w)
{
	t_vect *c;

	c = malloc(sizeof(t_vect));
	if (!c)
		return (NULL);
	c->x = v->y * w->z - v->z * w->y;
	c->y = v->z * w->x - v->x * w->z;
	c->z = v->x * w->y - v->y * w->x;
	return (c);
}
