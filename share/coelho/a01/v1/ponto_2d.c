#include <stdlib.h>
#include <math.h>
#include "ponto_2d.h"

t_ponto2d* ponto2d_cria(float x, float y) {
    t_ponto2d* p = (t_ponto2d*)malloc(sizeof(t_ponto2d));
    if (p != NULL) {
        p->x = x;
        p->y = y;
    }
    return p;
}

void ponto2d_libera(t_ponto2d* p) {
    free(p);
}

int ponto2d_acessa(t_ponto2d* p, float* x, float* y) {
    if (p == NULL) return 0;
    if (x) *x = p->x;
    if (y) *y = p->y;
    return 1;
}

int ponto2d_atribui(t_ponto2d* p, float x, float y) {
    if (p == NULL) return 0;
    p->x = x;
    p->y = y;
    return 1;
}

float ponto2d_distancia(t_ponto2d* p1, t_ponto2d* p2) {
    if (p1 == NULL || p2 == NULL) return -1.0f;
    float dx = p2->x - p1->x;
    float dy = p2->y - p1->y;
    return sqrtf(dx * dx + dy * dy);
}
