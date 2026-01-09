#include "../mathme.h"
#include "../miniRT.h"
// c : camera

t_vect *RayEquation(t_vect *c, t_vect *d, int t)
{
	t_vect *p;

	p = malloc(sizeof(t_vect));
	if (!p)
		return (NULL);
	p = add_vect(c, scalar(d, t));
	return (p);
}

int *sphere(t_spher *s, t_vect *c, t_vect *d)
{
	int t;
	int delta;
	int a;
	int b;
	int ce;

	a = dot(d, d);
	b = 2 * dot(c - s->o, d);
	ce = dot(c - s->o, c - s->o) - s->r*s->r;

	delta = b*b - 4*a*ce;
	if (delta >= 0)
	{
		t = (-b - sqrt(delta)) / 2*a;
		if (t > (-b + sqrt(delta)) / 2*a)
			t = (-b + sqrt(delta)) / 2*a;
		return (t);
	}
	return (-1);
}

int plan(t_plan *pl, t_vect *c,t_vect *d)
{
	int t;

	if (dot(d, pl->norm) == 0)
		return (-1);
	t = dot(sub_vect(pl->poit, c), pl->norm) / dot(d, pl->norm);
	if (t < 0)
		return (-1);
	return (t);
}
