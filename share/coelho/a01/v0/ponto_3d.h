#ifndef PONTO_3D_H
# define PONTO_3D_H

typedef struct s_ponto3d
{
	float	x;
	float	y;
	float	z;
}			t_ponto3d;

t_ponto3d	*ponto_cria(float x, float y, float z);
void		ponto_libera(t_ponto3d *p);
int			ponto_acessa(t_ponto3d *p, float *x, float *y, float *z);
int			ponto_atribui(t_ponto3d *p, float x, float y, float z);
float		ponto_distancia(t_ponto3d *p1, t_ponto3d *p2);

#endif
