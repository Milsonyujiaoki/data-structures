#include "cubo.h"
#include "ponto_3d.h"
#include <stdlib.h>

t_cubo	*cubo_cria(t_ponto3d p, float lado)
{
	t_cubo	*c;

	if (lado < 0)
		return (NULL);
	c = (t_cubo *)malloc(sizeof(t_cubo));
	if (c != NULL)
	{
		c->p.x = p.x;
		c->p.y = p.y;
		c->p.z = p.z;
		c->lado = lado;
	}
	return (c);
}

void	cubo_libera(t_cubo *c)
{
	free(c);
}

int	cubo_acessa(t_cubo *c, float *x, float *y, float *z, float *lado)
{
	if (c == NULL)
		return (0);
	if (x != NULL)
		*x = c->p.x;
	if (y != NULL)
		*y = c->p.y;
	if (z != NULL)
		*z = c->p.z;
	if (lado != NULL)
		*lado = c->lado;
	return (1);
}

int	cubo_atribui(t_cubo *c, t_ponto3d p, float lado)
{
	if (c == NULL)
		return (0);
	c->p.x = p.x;
	c->p.y = p.y;
	c->p.z = p.z;
	c->lado = lado;
	return (1);
}

float	cubo_volume(t_cubo *c)
{
	if (c == NULL)
		return (-1.0f);
	return (c->lado * c->lado * c->lado);
}

float	cubo_area(t_cubo *c)
{
	if (c == NULL)
		return (-1.0f);
	return ((c->lado * c->lado) * 6.0f);
}

float	lado_area(t_cubo *c, float *lado)
{
	if (c == NULL)
		return (-1.0f);
	if (lado != NULL)
	{
		*lado = c->lado;
	}
	return (c->lado * c->lado);
}
