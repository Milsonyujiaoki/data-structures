#ifndef FORMAS_3D_H
#define FORMAS_3D_H

#include "ponto_3d.h"

// --- CUBO ---
typedef struct s_cubo {
    t_ponto3d* vertices[8];
    float      lado;
} t_cubo;

t_cubo* cubo_cria(t_ponto3d p_ancora, float lado);
void    cubo_libera(t_cubo* c);
float   cubo_volume(t_cubo* c);
float   cubo_area_total(t_cubo* c);
float   cubo_area_face(t_cubo* c);

// --- ESFERA ---
typedef struct s_esfera {
    t_ponto3d* centro;
    float      raio;
} t_esfera;

t_esfera* esfera_cria(t_ponto3d centro, float raio);
void      esfera_libera(t_esfera* e);
float     esfera_volume(t_esfera* e);
float     esfera_area_total(t_esfera* e);

// --- CILINDRO ---
typedef struct s_cilindro {
    t_ponto3d* centro_base;
    float      raio;
    float      altura;
} t_cilindro;

t_cilindro* cilindro_cria(t_ponto3d centro_base, float raio, float altura);
void        cilindro_libera(t_cilindro* c);
float       cilindro_volume(t_cilindro* c);
float       cilindro_area_total(t_cilindro* c);
float       cilindro_area_face(t_cilindro* c, int tipo);

// --- PIRÂMIDE (Base Quadrada) ---
typedef struct s_piramide {
    t_ponto3d* vertices_base[4];
    t_ponto3d* topo;
    float      lado_base;
    float      altura;
} t_piramide;

t_piramide* piramide_cria(t_ponto3d centro_base, float lado_base, float altura);
void        piramide_libera(t_piramide* p);
float       piramide_volume(t_piramide* p);
float       piramide_area_total(t_piramide* p);

#endif
