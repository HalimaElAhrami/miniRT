#include <mathme.h>

t_color *sphereligth(t_spher *s,t_vect *c, t_vect *d, t_light *light, t_ambient *ambl)
{
	t_vect *p;
	t_vect *n;
	t_vect *l;
	int t;
	t_color *color;

	t = sphere(s->r, s->o, c, d);
	p = RayEquation(c, d, t);
	n = normalization(sub_vect(p, c));
	l = normalization(sub_vect(light->l, p));
	if (dot(n, l) <= 0)
	{
		color->r = 0;
		color->g = 0;
		color->b = 0;
	}
	else
	{
		color->r = s->col->r * light->col->r * dot(n, l);
		color->g = s->col->g * light->col->g * dot(n, l);
		color->b = s->col->b * light->col->b * dot(n, l);
	}
	ambl->col->r = s->col->r * ambl->ratio;
	ambl->col->g = s->col->g * ambl->ratio;
	ambl->col->b = s->col->b * ambl->ratio;
	color->r += ambl->col->r;
	color->g += ambl->col->g;
	color->b += ambl->col->b;
	if (color->r > 1)
		color->r = 1;
	if (color->g > 1)
		color->g = 1;
	if (color->b > 1)
		color->b = 1;
	return (color);
}
t_color *planlight(t_plan *pl,t_vect *c, t_vect *d, t_light *light, t_ambient *ambl)
{
	t_vect *p;
	t_vect *n;
	t_vect *l;
	int t;
	t_color *color;

	t = plan(pl, c, d);
	p = RayEquation(c, d, t);
	n = pl->norm;
	l = normalization(sub_vect(light->l, p));
	if (dot(n, l) <= 0)
	{
		color->r = 0;
		color->g = 0;
		color->b = 0;
	}
	else
	{
		color->r = pl->col->r * light->col->r * dot(n, l);
		color->g = pl->col->g * light->col->g * dot(n, l);
		color->b = pl->col->b * light->col->b * dot(n, l);
	}
	ambl->col->r = pl->col->r * ambl->ratio;
	ambl->col->g = pl->col->g * ambl->ratio;
	ambl->col->b = pl->col->b * ambl->ratio;
	color->r += ambl->col->r;
	color->g += ambl->col->g;
	color->b += ambl->col->b;
	if (color->r > 1)
		color->r = 1;
	if (color->g > 1)
		color->g = 1;
	if (color->b > 1)
		color->b = 1;
	return (color);
}
