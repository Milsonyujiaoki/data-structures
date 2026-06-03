#include "cubo.h"
#include <stdio.h>

int	main(void)
{
	t_ponto3d	ponto_inicial;
	t_cubo		*meu_cubo;
	float		bkp_lado;
	float		area_face;

	// Cria o ponto inicial na mão (fora da memória dinâmica)
	ponto_inicial = (t_ponto3d){1.0f, 2.0f, 3.0f};
	// Cria o cubo com base nesse ponto e lado igual a 4.0
	meu_cubo = cubo_cria(ponto_inicial, 4.0f);
	if (meu_cubo != NULL)
	{
		bkp_lado = 0;
		area_face = lado_area(meu_cubo, &bkp_lado);
		printf("Lado do cubo extraido: %.2f\n", bkp_lado);
		printf("Area de uma face: %.2f\n", area_face);
		printf("Volume total do cubo: %.2f\n", cubo_volume(meu_cubo));
		cubo_libera(meu_cubo);
	}
	return (0);
}
