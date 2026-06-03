#include <stdlib.h>
#include <math.h>
#include "ponto_3d.h"

t_ponto3d* ponto3d_cria(float x, float y, float z) {
    t_ponto3d* p = (t_ponto3d*)malloc(sizeof(t_ponto3d));
    if (p != NULL) {
        p->x = x;
        p->y = y;
        p->z = z;
    }
    return p;
}

void ponto3d_libera(t_ponto3d* p) {
    free(p);
}

int ponto3d_acessa(t_ponto3d* p, float* x, float* y, float* z) {
    if (p == NULL) return 0;
    if (x) *x = p->x;
    if (y) *y = p->y;
    if (z) *z = p->z;
    return 1;
}

int ponto3d_atribui(t_ponto3d* p, float x, float y, float z) {
    if (p == NULL) return 0;
    p->x = x;
    p->y = y;
    p->z = z;
    return 1;
}

float ponto3d_distancia(t_ponto3d* p1, t_ponto3d* p2) {
    if (p1 == NULL || p2 == NULL) return -1.0f;
    float dx = p2->x - p1->x;
    float dy = p2->y - p1->y;
    float dz = p2->z - p1->z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}
