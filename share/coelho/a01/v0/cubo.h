#ifndef CUBO_H
# define CUBO_H

# include "ponto_3d.h"

typedef struct s_cubo
{
	t_ponto3d	p;
	float		lado;
}				t_cubo;

t_cubo			*cubo_cria(t_ponto3d p, float lado);

void			cubo_libera(t_cubo *c);

int				cubo_acessa(t_cubo *c, float *x, float *y, float *z,
					float *lado);
int				cubo_atribui(t_cubo *c, t_ponto3d p, float lado);

float			cubo_volume(t_cubo *c);

float			cubo_area(t_cubo *c);

float			lado_area(t_cubo *c, float *lado);

#endif
