#include "ponto.h"
#include <stdio.h>
#include <stdlib.h>

int	main(void)
{
	float	d;

	Ponto *p, *q;
	p = ponto_cria(0, 0);
	q = ponto_cria(10, 50);
	d = ponto_distancia(p, q);
	printf("Distancia entre os pontos é: %f\n", d);
	ponto_libera(p);
	ponto_libera(q);
	return (0);
}
