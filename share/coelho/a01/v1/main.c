#include <stdlib.h>
#include "mlx/mlx.h"
#include "render.h"

int trata_teclado(int keycode, void *param) {
	(void)param;
    if (keycode == 65307) exit(0);
    return (0);
}

int main(void) {
    t_janela* janela = j_cria(1200, 800, "Showroom Geometrico Robustecido - TAD");
    if (!janela) return (1);

    // ========================================================================
    // DISPOSIÇÃO 2D (Painel Lateral Esquerdo)
    // ========================================================================
    t_ponto2d c_centro = {120.0f, 120.0f};
    t_circulo* circulo = circulo_cria(c_centro, 45.0f);
    preenche_circulo2d(janela, circulo, 0x00FF00, 1.0f); // Preenchimento verde com Luz

    t_ponto2d r_ancora = {45.0f, 220.0f};
    t_retangulo* retangulo = retangulo_cria(r_ancora, 150.0f, 75.0f);
    preenche_retangulo2d(janela, retangulo, 0x0000FF, 1.0f); // Preenchimento azul com Luz

    t_ponto2d q_ancora = {45.0f, 360.0f};
    t_retangulo* quadrado = quadrado_cria(q_ancora, 80.0f);
    preenche_retangulo2d(janela, quadrado, 0xFF00FF, 0.8f); // Quadrado preenchido via Retângulo

    t_ponto2d t1 = {120.0f, 480.0f}, t2 = {45.0f, 580.0f}, t3 = {195.0f, 580.0f};
    t_triangulo* triangulo = triangulo_cria(t1, t2, t3);
    preenche_triangulo2d(janela, t1, t2, t3, aplica_luz(0x00FFFF, 0.9f)); // Triângulo Sólido Ciano

    // Divisória Estética de Interface
    t_ponto2d div1 = {260.0f, 0.0f}, div2 = {260.0f, 800.0f};
    t_linha divisor = {&div1, &div2};
    desenha_linha2d(janela, &divisor, 0x444444);

    // ========================================================================
    // DISPOSIÇÃO 3D HARMONIZADA (Dentro da Sala Espacial)
    // ========================================================================
    desenha_sala_3d(janela, 0x555555);

    // 1. O CUBO 
    t_ponto3d pos_cubo = {0.0f, 150.0f, 100.0f}; 
    t_cubo* cubo3d = cubo_cria(pos_cubo, 90.0f);
    desenha_cubo3d(janela, cubo3d, 0xFF0000); 

    // 2. A PIRÂMIDE 
    t_ponto3d pos_piramide = {-110.0f, 150.0f, 0.0f}; 
    t_piramide* piramide3d = piramide_cria(pos_piramide, 110.0f, 150.0f);
    desenha_piramide3d(janela, piramide3d, 0xEEEE00); 

    // 3. A ESFERA 
    t_ponto3d pos_esfera = {195.0f, -180.0f, 260.0f};
    t_esfera* esfera3d = esfera_cria(pos_esfera, 65.0f);
    desenha_esfera3d(janela, esfera3d, 0x00DFFF); 

    // 4. O CILINDRO
    t_ponto3d pos_cilindro = {250.0f, 180.0f, 10.0f};
    t_cilindro* cilindro3d = cilindro_cria(pos_cilindro, 50.0f, 120.0f);
    desenha_cilindro3d(janela, cilindro3d, 0xFF00FF);

    // Loops do Servidor Gráfico
    mlx_key_hook(janela->win_ptr, trata_teclado, NULL);
    mlx_loop(janela->mlx_ptr);

    // Desalocação Dinâmica Completa
    circulo_libera(circulo); retangulo_libera(retangulo); retangulo_libera(quadrado); triangulo_libera(triangulo);
    cubo_libera(cubo3d); piramide_libera(piramide3d); esfera_libera(esfera3d); cilindro_libera(cilindro3d);
    j_libera(janela);

    return (0);
}
