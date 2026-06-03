#ifndef RENDER_H
#define RENDER_H

#include "ponto_2d.h"
#include "ponto_3d.h"
#include "formas_2d.h"
#include "formas_3d.h"

typedef struct s_janela {
    void* mlx_ptr;
    void* win_ptr;
    int   largura;
    int   altura;
} t_janela;

t_janela* j_cria(int largura, int altura, char* titulo);
void      j_libera(t_janela* j);
void      coloca_pixel(t_janela* j, int x, int y, int cor);

int          aplica_luz(int cor, float intensidade);

// Desenho de Linhas e Contornos 2D
void desenha_ponto2d(t_janela* j, t_ponto2d* p, int cor);
void desenha_linha2d(t_janela* j, t_linha* l, int cor);
void desenha_retangulo2d(t_janela* j, t_retangulo* r, int cor);
void desenha_triangulo2d(t_janela* j, t_triangulo* t, int cor);
void desenha_circulo2d(t_janela* j, t_circulo* c, int cor);

// Preenchimento Sólido 2D com Intensidade de Luz
void preenche_triangulo2d(t_janela* j, t_ponto2d p1, t_ponto2d p2, t_ponto2d p3, int cor);
void preenche_retangulo2d(t_janela* j, t_retangulo* r, int cor, float intensidade);
void preenche_circulo2d(t_janela* j, t_circulo* c, int cor, float intensidade);

// Projeções, Cenário e Sólidos 3D
t_ponto2d projeta_ponto(t_ponto3d* p, int largura_tela, int altura_tela);
void      desenha_aresta_3d(t_janela* j, t_ponto3d* p1, t_ponto3d* p2, int cor);
void      desenha_sala_3d(t_janela* j, int cor);
void      desenha_cubo3d(t_janela* j, t_cubo* c, int cor);
void      desenha_piramide3d(t_janela* j, t_piramide* p, int cor);
void      desenha_cilindro3d(t_janela* j, t_cilindro* c, int cor);
void      desenha_esfera3d(t_janela* j, t_esfera* e, int cor);

#endif
