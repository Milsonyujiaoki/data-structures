#include <stdlib.h>
#include <math.h>
#include "formas_2d.h"

// --- IMPLEMENTAÇÃO DA LINHA ---
t_linha* linha_cria(t_ponto2d p1, t_ponto2d p2) {
    t_linha* l = malloc(sizeof(t_linha));
    if (l) {
        l->p1 = ponto2d_cria(p1.x, p1.y);
        l->p2 = ponto2d_cria(p2.x, p2.y);
    }
    return l;
}
void linha_libera(t_linha* l) {
    if (!l) return;
    ponto2d_libera(l->p1);
    ponto2d_libera(l->p2);
    free(l);
}
float linha_comprimento(t_linha* l) {
    if (!l) return -1.0f;
    return ponto2d_distancia(l->p1, l->p2);
}

// --- IMPLEMENTAÇÃO DO RETÂNGULO / QUADRADO ---
t_retangulo* retangulo_cria(t_ponto2d p_ancora, float largura, float altura) {
    if (largura < 0 || altura < 0) return NULL;
    t_retangulo* r = malloc(sizeof(t_retangulo));
    if (!r) return NULL;

    r->largura = largura;
    r->altura = altura;

    // Gerando os 4 vértices
    r->vertices[0] = ponto2d_cria(p_ancora.x,           p_ancora.y);
    r->vertices[1] = ponto2d_cria(p_ancora.x + largura, p_ancora.y);
    r->vertices[2] = ponto2d_cria(p_ancora.x + largura, p_ancora.y + altura);
    r->vertices[3] = ponto2d_cria(p_ancora.x,           p_ancora.y + altura);

    // Conectando com linhas
    r->linhas[0] = linha_cria(*(r->vertices[0]), *(r->vertices[1]));
    r->linhas[1] = linha_cria(*(r->vertices[1]), *(r->vertices[2]));
    r->linhas[2] = linha_cria(*(r->vertices[2]), *(r->vertices[3]));
    r->linhas[3] = linha_cria(*(r->vertices[3]), *(r->vertices[0]));

    return r;
}
t_retangulo* quadrado_cria(t_ponto2d p_ancora, float lado) {
    return retangulo_cria(p_ancora, lado, lado);
}
void retangulo_libera(t_retangulo* r) {
    if (!r) return;
    for (int i = 0; i < 4; i++) {
        ponto2d_libera(r->vertices[i]);
        linha_libera(r->linhas[i]);
    }
    free(r);
}
float retangulo_area(t_retangulo* r) {
    if (!r) return -1.0f;
    return r->largura * r->altura;
}

// --- IMPLEMENTAÇÃO DO TRIÂNGULO ---
t_triangulo* triangulo_cria(t_ponto2d p1, t_ponto2d p2, t_ponto2d p3) {
    t_triangulo* t = malloc(sizeof(t_triangulo));
    if (!t) return NULL;

    t->vertices[0] = ponto2d_cria(p1.x, p1.y);
    t->vertices[1] = ponto2d_cria(p2.x, p2.y);
    t->vertices[2] = ponto2d_cria(p3.x, p3.y);

    t->linhas[0] = linha_cria(p1, p2);
    t->linhas[1] = linha_cria(p2, p3);
    t->linhas[2] = linha_cria(p3, p1); // ajuste para garantir fechamento
    t->linhas[2] = linha_cria(p3, p1);

    return t;
}
void triangulo_libera(t_triangulo* t) {
    if (!t) return;
    for (int i = 0; i < 3; i++) {
        ponto2d_libera(t->vertices[i]);
        linha_libera(t->linhas[i]);
    }
    free(t);
}
float triangulo_area(t_triangulo* t) {
    if (!t) return -1.0f;
    // Fórmula baseada nas coordenadas (Determinante)
    float a = t->vertices[0]->x * (t->vertices[1]->y - t->vertices[2]->y);
    float b = t->vertices[1]->x * (t->vertices[2]->y - t->vertices[0]->y);
    float c = t->vertices[2]->x * (t->vertices[0]->y - t->vertices[1]->y);
    return fabsf((a + b + c) / 2.0f);
}

// --- IMPLEMENTAÇÃO DO CÍRCULO ---
t_circulo* circulo_cria(t_ponto2d centro, float raio) {
    if (raio < 0) return NULL;
    t_circulo* c = malloc(sizeof(t_circulo));
    if (c) {
        c->centro = ponto2d_cria(centro.x, centro.y);
        c->raio = raio;
    }
    return c;
}
void circulo_libera(t_circulo* c) {
    if (!c) return;
    ponto2d_libera(c->centro);
    free(c);
}
float circulo_area(t_circulo* c) {
    if (!c) return -1.0f;
    return 3.14159265f * c->raio * c->raio;
}
