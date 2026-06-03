#include "ponto_3d.h"
#include <math.h>
#include <stdlib.h>

t_ponto3d	*ponto_cria(float x, float y, float z)
{
	t_ponto3d	*p;

	p = malloc(sizeof(t_ponto3d));
	if (p != NULL)
	{
		p->x = x;
		p->y = y;
		p->z = z;
	}
	return (p);
}

void	ponto_libera(t_ponto3d *p)
{
	free(p);
}

int	ponto_acessa(t_ponto3d *p, float *x, float *y, float *z)
{
	if (p == NULL)
		return (0);
	*x = p->x;
	*y = p->y;
	*z = p->z;
	return (1);
}

int	ponto_atribui(t_ponto3d *p, float x, float y, float z)
{
	if (p == NULL)
		return (0);
	p->x = x;
	p->y = y;
	p->z = z;
	return (1);
}

float	ponto_distancia(t_ponto3d *p1, t_ponto3d *p2)
{
	float	dx;
	float	dy;
	float	dz;

	if (p1 == NULL || p2 == NULL)
		return (-1.0f);
	dx = p2->x - p1->x;
	dy = p2->y - p1->y;
	dz = p2->z - p1->z;
	return (sqrtf((dx * dx) + (dy * dy) + (dz * dz)));
}
