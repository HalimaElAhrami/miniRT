// #include <mathme.h>
#include "ma.h"
#include "../mathme.h"

#include "../miniRT.h"

t_color *sphereligth(t_sp *s,t_vect *c, t_vect *d, t_ligt *light, t_ambient *ambl)
{
	t_vect *p;
	t_vect *n;
	t_vect *l;
	int t;
	t_color *colr;

	colr = malloc(sizeof(t_color));
    if (!colr)
        return NULL;
	t = sphere(s->ray, s->center, c, d);
	p = RayEquation(c, d, t);
	n = normalization(sub_vect(p, c));
	l = normalization(sub_vect(light->l, p));
	if (dot(n, l) <= 0)
	{
		colr->r = 0;
		colr->g = 0;
		colr->b = 0;
	}
	else
	{
		colr->r = s->color.r * light->col->r * dot(n, l);
		colr->g = s->color.g * light->col->g * dot(n, l);
		colr->b = s->color.b * light->col->b * dot(n, l);
	}
	ambl->color.r = s->color.r * ambl->ratio;
	ambl->color.g = s->color.g * ambl->ratio;
	ambl->color.b = s->color.b * ambl->ratio;
	colr->r += ambl->color.r;
	colr->g += ambl->color.g;
	colr->b += ambl->color.b;
	if (colr->r > 1)
		colr->r = 1;
	if (colr->g > 1)
		colr->g = 1;
	if (colr->b > 1)
		colr->b = 1;
	return (colr);
}
// t_color *planlight(t_plan *pl,t_vect *c, t_vect *d, t_light *light, t_ambient *ambl)
// {
// 	t_vect *p;
// 	t_vect *n;
// 	t_vect *l;
// 	int t;
// 	t_color *color;

// 	t_color *color = malloc(sizeof(t_color));
// 	if (!color)
//         return NULL;
// 	t = plan(pl, c, d);
// 	p = RayEquation(c, d, t);
// 	n = pl->norm;
// 	l = normalization(sub_vect(light->l, p));
// 	if (dot(n, l) <= 0)
// 	{
// 		color->r = 0;
// 		color->g = 0;
// 		color->b = 0;
// 	}
// 	else
// 	{
// 		color->r = pl->col->r * light->col->r * dot(n, l);
// 		color->g = pl->col->g * light->col->g * dot(n, l);
// 		color->b = pl->col->b * light->col->b * dot(n, l);
// 	}
// 	ambl->col->r = pl->col->r * ambl->ratio;
// 	ambl->col->g = pl->col->g * ambl->ratio;
// 	ambl->col->b = pl->col->b * ambl->ratio;
// 	color->r += ambl->col->r;
// 	color->g += ambl->col->g;
// 	color->b += ambl->col->b;
// 	if (color->r > 1)
// 		color->r = 1;
// 	if (color->g > 1)
// 		color->g = 1;
// 	if (color->b > 1)
// 		color->b = 1;
// 	return (color);
// }
