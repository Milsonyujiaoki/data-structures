#include <stdlib.h>
#include <math.h>
#include "ponto.h"

// The struct is hidden here to ensure encapsulation
struct ponto {
    float x;
    float y;
};

Ponto* ponto_cria(float x, float y) {
    Ponto* p = (Ponto*) malloc(sizeof(Ponto));
    if (p != NULL) {
        p->x = x;
        p->y = y;
    }
    return p;
}

void ponto_libera(Ponto* p) {
    free(p);
}

int ponto_acessa(Ponto* p, float* x, float* y) {
    if (p == NULL) return 0; // Failure
    *x = p->x;
    *y = p->y;
    return 1; // Success
}

int ponto_atribui(Ponto* p, float x, float y) {
    if (p == NULL) return 0; // Failure
    p->x = x;
    p->y = y;
    return 1; // Success
}

float ponto_distancia(Ponto* p1, Ponto* p2) {
    if (p1 == NULL || p2 == NULL) return -1.0; // Error handling
    float dx = p2->x - p1->x;
    float dy = p2->y - p1->y;
    return sqrtf(dx * dx + dy * dy);
}
