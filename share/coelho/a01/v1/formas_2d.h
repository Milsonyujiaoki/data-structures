#ifndef FORMAS_2D_H
#define FORMAS_2D_H

#include "ponto_2d.h"

// --- LINHA ---
typedef struct s_linha {
    t_ponto2d* p1;
    t_ponto2d* p2;
} t_linha;

t_linha* linha_cria(t_ponto2d p1, t_ponto2d p2);
void     linha_libera(t_linha* l);
float    linha_comprimento(t_linha* l);

// --- RETÂNGULO E QUADRADO ---
typedef struct s_retangulo {
    t_ponto2d* vertices[4];
    t_linha* linhas[4];
    float      largura;
    float      altura;
} t_retangulo;

t_retangulo* retangulo_cria(t_ponto2d p_ancora, float largura, float altura);
t_retangulo* quadrado_cria(t_ponto2d p_ancora, float lado);
void         retangulo_libera(t_retangulo* r);
float        retangulo_area(t_retangulo* r);

// --- TRIÂNGULO ---
typedef struct s_triangulo {
    t_ponto2d* vertices[3];
    t_linha* linhas[3];
} t_triangulo;

t_triangulo* triangulo_cria(t_ponto2d p1, t_ponto2d p2, t_ponto2d p3);
void         triangulo_libera(t_triangulo* t);
float        triangulo_area(t_triangulo* t);

// --- CÍRCULO ---
typedef struct s_circulo {
    t_ponto2d* centro;
    float      raio;
} t_circulo;

t_circulo* circulo_cria(t_ponto2d centro, float raio);
void       circulo_libera(t_circulo* c);
float      circulo_area(t_circulo* c);

#endif
