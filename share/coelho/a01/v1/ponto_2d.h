#ifndef PONTO_2D_H
#define PONTO_2D_H

typedef struct s_ponto2d {
    float x;
    float y;
} t_ponto2d;

t_ponto2d* ponto2d_cria(float x, float y);
void       ponto2d_libera(t_ponto2d* p);
int        ponto2d_acessa(t_ponto2d* p, float* x, float* y);
int        ponto2d_atribui(t_ponto2d* p, float x, float y);
float      ponto2d_distancia(t_ponto2d* p1, t_ponto2d* p2);

#endif
