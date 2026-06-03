#include <stdlib.h>
#include <math.h>
#include "formas_3d.h"

t_cubo* cubo_cria(t_ponto3d p, float lado) {
    if (lado < 0) return NULL;
    t_cubo* c = malloc(sizeof(t_cubo));
    if (!c) return NULL;
    c->lado = lado;
    c->vertices[0] = ponto3d_cria(p.x,        p.y,        p.z);
    c->vertices[1] = ponto3d_cria(p.x + lado, p.y,        p.z);
    c->vertices[2] = ponto3d_cria(p.x + lado, p.y + lado, p.z);
    c->vertices[3] = ponto3d_cria(p.x,        p.y + lado, p.z);
    c->vertices[4] = ponto3d_cria(p.x,        p.y,        p.z + lado);
    c->vertices[5] = ponto3d_cria(p.x + lado, p.y,        p.z + lado);
    c->vertices[6] = ponto3d_cria(p.x + lado, p.y + lado, p.z + lado);
    c->vertices[7] = ponto3d_cria(p.x,        p.y + lado, p.z + lado);
    return c;
}

void cubo_libera(t_cubo* c) {
    if (!c) return;
    for (int i = 0; i < 8; i++) ponto3d_libera(c->vertices[i]);
    free(c);
}

t_esfera* esfera_cria(t_ponto3d centro, float raio) {
    if (raio < 0) return NULL;
    t_esfera* e = malloc(sizeof(t_esfera));
    if (e) {
        e->centro = ponto3d_cria(centro.x, centro.y, centro.z);
        e->raio = raio;
    }
    return e;
}
void esfera_libera(t_esfera* e) { if (e) { ponto3d_libera(e->centro); free(e); } }

t_cilindro* cilindro_cria(t_ponto3d centro_base, float raio, float altura) {
    if (raio < 0 || altura < 0) return NULL;
    t_cilindro* c = malloc(sizeof(t_cilindro));
    if (c) {
        c->centro_base = ponto3d_cria(centro_base.x, centro_base.y, centro_base.z);
        c->raio = raio;
        c->altura = altura;
    }
    return c;
}
void cilindro_libera(t_cilindro* c) { if (c) { ponto3d_libera(c->centro_base); free(c); } }

t_piramide* piramide_cria(t_ponto3d cb, float lado_base, float altura) {
    if (lado_base < 0 || altura < 0) return NULL;
    t_piramide* p = malloc(sizeof(t_piramide));
    if (!p) return NULL;
    p->lado_base = lado_base;
    p->altura = altura;
    float hlb = lado_base / 2.0f;
    p->vertices_base[0] = ponto3d_cria(cb.x - hlb, cb.y + hlb, cb.z - hlb);
    p->vertices_base[1] = ponto3d_cria(cb.x + hlb, cb.y + hlb, cb.z - hlb);
    p->vertices_base[2] = ponto3d_cria(cb.x + hlb, cb.y + hlb, cb.z + hlb);
    p->vertices_base[3] = ponto3d_cria(cb.x - hlb, cb.y + hlb, cb.z + hlb);
    p->topo = ponto3d_cria(cb.x, cb.y - altura, cb.z); 
    return p;
}
void piramide_libera(t_piramide* p) {
    if (!p) return;
    for (int i = 0; i < 4; i++) ponto3d_libera(p->vertices_base[i]);
    ponto3d_libera(p->topo);
    free(p);
}
