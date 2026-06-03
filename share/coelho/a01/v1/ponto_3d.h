#ifndef PONTO_3D_H
#define PONTO_3D_H

typedef struct s_ponto3d {
    float x;
    float y;
    float z;
} t_ponto3d;

t_ponto3d* ponto3d_cria(float x, float y, float z);
void       ponto3d_libera(t_ponto3d* p);
int        ponto3d_acessa(t_ponto3d* p, float* x, float* y, float* z);
int        ponto3d_atribui(t_ponto3d* p, float x, float y, float z);
float      ponto3d_distancia(t_ponto3d* p1, t_ponto3d* p2);

#endif
