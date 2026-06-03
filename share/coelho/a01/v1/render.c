#include <stdlib.h>
#include <math.h>
#include "mlx/mlx.h"
#include "render.h"

// ============================================================================
// PROTÓTIPOS DE FUNÇÕES AUXILIARES INTERNAS
// ============================================================================

static float min3(float a, float b, float c);
static float max3(float a, float b, float c);
static float sinal_triangulo(t_ponto2d p1, t_ponto2d p2, t_ponto2d p3);
static void  linha_horizontal(t_janela* j, int x_inicio, int x_fim, int y, int cor);

// ============================================================================
// GERENCIAMENTO DA JANELA E PRIMITIVAS DE CONTORNO
// ============================================================================

t_janela* j_cria(int largura, int altura, char* titulo) {
    t_janela* j = malloc(sizeof(t_janela));
    if (!j) return NULL;
    j->mlx_ptr = mlx_init();
    if (!j->mlx_ptr) { free(j); return NULL; }
    j->win_ptr = mlx_new_window(j->mlx_ptr, largura, altura, titulo);
    if (!j->win_ptr) { free(j); return NULL; }
    j->largura = largura;
    j->altura = altura;
    return j;
}

void j_libera(t_janela* j) {
    if (!j) return;
    mlx_destroy_window(j->mlx_ptr, j->win_ptr);
    free(j);
}

void coloca_pixel(t_janela* j, int x, int y, int cor) {
    if (x >= 0 && x < j->largura && y >= 0 && y < j->altura) {
        mlx_pixel_put(j->mlx_ptr, j->win_ptr, x, y, cor);
    }
}

void desenha_ponto2d(t_janela* j, t_ponto2d* p, int cor) {
    if (j && p) coloca_pixel(j, (int)p->x, (int)p->y, cor);
}

void desenha_linha2d(t_janela* j, t_linha* l, int cor) {
    if (!j || !l) return;
    int x1 = (int)l->p1->x, y1 = (int)l->p1->y;
    int x2 = (int)l->p2->x, y2 = (int)l->p2->y;
    int dx = abs(x2 - x1), sx = x1 < x2 ? 1 : -1;
    int dy = -abs(y2 - y1), sy = y1 < y2 ? 1 : -1;
    int err = dx + dy, e2;

    while (1) {
        coloca_pixel(j, x1, y1, cor);
        if (x1 == x2 && y1 == y2) break;
        e2 = 2 * err;
        if (e2 >= dy) { err += dy; x1 += sx; }
        if (e2 <= dx) { err += dx; y1 += sy; }
    }
}

void desenha_retangulo2d(t_janela* j, t_retangulo* r, int cor) {
    if (!j || !r) return;
    for (int i = 0; i < 4; i++) desenha_linha2d(j, r->linhas[i], cor);
}

void desenha_triangulo2d(t_janela* j, t_triangulo* t, int cor) {
    if (!j || !t) return;
    for (int i = 0; i < 3; i++) desenha_linha2d(j, t->linhas[i], cor);
}

void desenha_circulo2d(t_janela* j, t_circulo* c, int cor) {
    if (!j || !c) return;
    int cx = (int)c->centro->x, cy = (int)c->centro->y, r = (int)c->raio;
    int x = 0, y = r, d = 3 - 2 * r;

    while (y >= x) {
        coloca_pixel(j, cx + x, cy + y, cor); coloca_pixel(j, cx - x, cy + y, cor);
        coloca_pixel(j, cx + x, cy - y, cor); coloca_pixel(j, cx - x, cy - y, cor);
        coloca_pixel(j, cx + y, cy + x, cor); coloca_pixel(j, cx - y, cy + x, cor);
        coloca_pixel(j, cx + y, cy - x, cor); coloca_pixel(j, cx - y, cy - x, cor);
        x++;
        if (d > 0) { y--; d = d + 4 * (x - y) + 10; }
        else d = d + 4 * x + 6;
    }
}

// ============================================================================
// RASTERIZAÇÃO E PREENCHIMENTO SÓLIDO 2D (COMPLETADO)
// ============================================================================

void preenche_retangulo2d(t_janela* j, t_retangulo* r, int cor, float intensidade) {
    if (!j || !r) return;

    int cor_iluminada = aplica_luz(cor, intensidade);
    int x_inicio = (int)r->vertices[0]->x;
    int y_inicio = (int)r->vertices[0]->y;
    int x_fim = x_inicio + (int)r->largura;
    int y_fim = y_inicio + (int)r->altura;

    for (int y = y_inicio; y < y_fim; y++) {
        for (int x = x_inicio; x < x_fim; x++) {
            coloca_pixel(j, x, y, cor_iluminada);
        }
    }
}

void preenche_circulo2d(t_janela* j, t_circulo* c, int cor, float intensidade) {
    if (!j || !c) return;

    int cor_final = aplica_luz(cor, intensidade);
    int cx = (int)c->centro->x, cy = (int)c->centro->y, r = (int)c->raio;
    int x = 0, y = r, d = 3 - 2 * r;

    while (y >= x) {
        linha_horizontal(j, cx - x, cx + x, cy + y, cor_final);
        linha_horizontal(j, cx - x, cx + x, cy - y, cor_final);
        linha_horizontal(j, cx - y, cx + y, cy + x, cor_final);
        linha_horizontal(j, cx - y, cx + y, cy - x, cor_final);
        x++;
        if (d > 0) { y--; d = d + 4 * (x - y) + 10; }
        else d = d + 4 * x + 6;
    }
}

void preenche_triangulo2d(t_janela* j, t_ponto2d p1, t_ponto2d p2, t_ponto2d p3, int cor) {
    if (!j) return;
    int min_x = (int)min3(p1.x, p2.x, p3.x), max_x = (int)max3(p1.x, p2.x, p3.x);
    int min_y = (int)min3(p1.y, p2.y, p3.y), max_y = (int)max3(p1.y, p2.y, p3.y);

    if (min_x < 0) min_x = 0;
    if (max_x >= j->largura) max_x = j->largura - 1;
    if (min_y < 0) min_y = 0;
    if (max_y >= j->altura) max_y = j->altura - 1;

    t_ponto2d p;
    for (int y = min_y; y <= max_y; y++) {
        for (int x = min_x; x <= max_x; x++) {
            p.x = (float)x; p.y = (float)y;
            float d1 = sinal_triangulo(p, p1, p2);
            float d2 = sinal_triangulo(p, p2, p3);
            float d3 = sinal_triangulo(p, p3, p1);
            if (!((d1 < 0 || d2 < 0 || d3 < 0) && (d1 > 0 || d2 > 0 || d3 > 0))) {
                coloca_pixel(j, x, y, cor);
            }
        }
    }
}

// ============================================================================
// CONSTRUÇÃO E PROJEÇÃO DO AMBIENTE 3D
// ============================================================================

t_ponto2d projeta_ponto(t_ponto3d* p, int largura_tela, int altura_tela) {
    t_ponto2d tela;
    float d = 450.0f; 
    float z_efetivo = p->z + 350.0f; 
    if (z_efetivo <= 0) z_efetivo = 0.1f;

    tela.x = (p->x * d) / z_efetivo + (largura_tela / 2.0f);
    tela.y = (p->y * d) / z_efetivo + (altura_tela / 2.0f);
    return tela;
}

void desenha_aresta_3d(t_janela* j, t_ponto3d* p1, t_ponto3d* p2, int cor) {
    t_ponto2d pt1 = projeta_ponto(p1, j->largura, j->altura);
    t_ponto2d pt2 = projeta_ponto(p2, j->largura, j->altura);
    t_linha linha_tela = { &pt1, &pt2 };
    desenha_linha2d(j, &linha_tela, cor);
}

void desenha_sala_3d(t_janela* j, int cor) {
    if (!j) return;
    t_ponto3d f0 = {-200, -250, 300}, f1 = {450, -250, 300}, f2 = {450, 250, 300}, f3 = {-200, 250, 300};
    t_ponto3d e0 = {-300, -400, -50}, e1 = {650, -400, -50}, e2 = {650, 400, -50}, e3 = {-300, 400, -50};

    t_ponto2d pf0 = projeta_ponto(&f0, j->largura, j->altura), pf1 = projeta_ponto(&f1, j->largura, j->altura);
    t_ponto2d pf2 = projeta_ponto(&f2, j->largura, j->altura), pf3 = projeta_ponto(&f3, j->largura, j->altura);
    t_ponto2d pe0 = projeta_ponto(&e0, j->largura, j->altura), pe1 = projeta_ponto(&e1, j->largura, j->altura);
    t_ponto2d pe2 = projeta_ponto(&e2, j->largura, j->altura), pe3 = projeta_ponto(&e3, j->largura, j->altura);

    t_linha l;
    l.p1 = &pf0; l.p2 = &pf1; desenha_linha2d(j, &l, cor); l.p1 = &pf1; l.p2 = &pf2; desenha_linha2d(j, &l, cor);
    l.p1 = &pf2; l.p2 = &pf3; desenha_linha2d(j, &l, cor); l.p1 = &pf3; l.p2 = &pf0; desenha_linha2d(j, &l, cor);
    l.p1 = &pe0; l.p2 = &pf0; desenha_linha2d(j, &l, cor); l.p1 = &pe1; l.p2 = &pf1; desenha_linha2d(j, &l, cor);
    l.p1 = &pe2; l.p2 = &pf2; desenha_linha2d(j, &l, cor); l.p1 = &pe3; l.p2 = &pf3; desenha_linha2d(j, &l, cor);
}

void desenha_cubo3d(t_janela* j, t_cubo* c, int cor) {
    if (!j || !c) return;
    t_ponto2d c0 = projeta_ponto(c->vertices[0], j->largura, j->altura), c1 = projeta_ponto(c->vertices[1], j->largura, j->altura);
    t_ponto2d c2 = projeta_ponto(c->vertices[2], j->largura, j->altura), c3 = projeta_ponto(c->vertices[3], j->largura, j->altura);
    t_ponto2d c4 = projeta_ponto(c->vertices[4], j->largura, j->altura), c5 = projeta_ponto(c->vertices[5], j->largura, j->altura);
    t_ponto2d c6 = projeta_ponto(c->vertices[6], j->largura, j->altura), c7 = projeta_ponto(c->vertices[7], j->largura, j->altura);

    preenche_triangulo2d(j, c0, c1, c2, aplica_luz(cor, 0.4f)); preenche_triangulo2d(j, c2, c3, c0, aplica_luz(cor, 0.4f)); 
    preenche_triangulo2d(j, c4, c5, c6, aplica_luz(cor, 1.0f)); preenche_triangulo2d(j, c6, c7, c4, aplica_luz(cor, 1.0f)); 
    preenche_triangulo2d(j, c0, c1, c5, aplica_luz(cor, 0.8f)); preenche_triangulo2d(j, c5, c4, c0, aplica_luz(cor, 0.8f)); 
    preenche_triangulo2d(j, c3, c2, c6, aplica_luz(cor, 0.5f)); preenche_triangulo2d(j, c6, c7, c3, aplica_luz(cor, 0.5f)); 
    preenche_triangulo2d(j, c0, c3, c7, aplica_luz(cor, 0.6f)); preenche_triangulo2d(j, c7, c4, c0, aplica_luz(cor, 0.6f)); 
    preenche_triangulo2d(j, c1, c2, c6, aplica_luz(cor, 0.7f)); preenche_triangulo2d(j, c6, c5, c1, aplica_luz(cor, 0.7f)); 

    for (int i = 0; i < 4; i++) {
        desenha_aresta_3d(j, c->vertices[i], c->vertices[(i+1)%4], 0xFFFFFF);
        desenha_aresta_3d(j, c->vertices[i+4], c->vertices[((i+1)%4)+4], 0xFFFFFF);
        desenha_aresta_3d(j, c->vertices[i], c->vertices[i+4], 0xFFFFFF);
    }
}

void desenha_piramide3d(t_janela* j, t_piramide* p, int cor) {
    if (!j || !p) return;
    t_ponto2d b0 = projeta_ponto(p->vertices_base[0], j->largura, j->altura), b1 = projeta_ponto(p->vertices_base[1], j->largura, j->altura);
    t_ponto2d b2 = projeta_ponto(p->vertices_base[2], j->largura, j->altura), b3 = projeta_ponto(p->vertices_base[3], j->largura, j->altura);
    t_ponto2d topo = projeta_ponto(p->topo, j->largura, j->altura);

    preenche_triangulo2d(j, b0, b1, b2, aplica_luz(cor, 0.4f)); preenche_triangulo2d(j, b2, b3, b0, aplica_luz(cor, 0.4f));
    preenche_triangulo2d(j, b0, b1, topo, aplica_luz(cor, 0.9f)); preenche_triangulo2d(j, b1, b2, topo, aplica_luz(cor, 0.7f));
    preenche_triangulo2d(j, b2, b3, topo, aplica_luz(cor, 0.5f)); preenche_triangulo2d(j, b3, b0, topo, aplica_luz(cor, 0.8f));
    
    t_linha l;
    l.p1 = &b0; l.p2 = &b1; desenha_linha2d(j, &l, 0xFFFFFF); l.p1 = &b1; l.p2 = &b2; desenha_linha2d(j, &l, 0xFFFFFF);
    l.p1 = &b2; l.p2 = &b3; desenha_linha2d(j, &l, 0xFFFFFF); l.p1 = &b3; l.p2 = &b0; desenha_linha2d(j, &l, 0xFFFFFF);
    l.p1 = &b0; l.p2 = &topo; desenha_linha2d(j, &l, 0xFFFFFF); l.p1 = &b1; l.p2 = &topo; desenha_linha2d(j, &l, 0xFFFFFF);
    l.p1 = &b2; l.p2 = &topo; desenha_linha2d(j, &l, 0xFFFFFF); l.p1 = &b3; l.p2 = &topo; desenha_linha2d(j, &l, 0xFFFFFF);
}

void desenha_cilindro3d(t_janela* j, t_cilindro* c, int cor) {
    if (!j || !c) return;
    int seg = 24; float pi = 3.14159265f;
    t_ponto3d v_inf[25], v_sup[25];

    for (int i = 0; i <= seg; i++) {
        float a = 2.0f * pi * (float)i / (float)seg;
        v_inf[i].x = c->centro_base->x + c->raio * cosf(a); v_inf[i].y = c->centro_base->y; v_inf[i].z = c->centro_base->z + c->raio * sinf(a);
        v_sup[i].x = c->centro_base->x + c->raio * cosf(a); v_sup[i].y = c->centro_base->y - c->altura; v_sup[i].z = c->centro_base->z + c->raio * sinf(a);
    }
    t_ponto3d s_3d = {c->centro_base->x, c->centro_base->y - c->altura, c->centro_base->z};
    t_ponto2d c_inf = projeta_ponto(c->centro_base, j->largura, j->altura), c_sup = projeta_ponto(&s_3d, j->largura, j->altura);

    for (int i = 0; i < seg; i++) {
        t_ponto2d bi0 = projeta_ponto(&v_inf[i], j->largura, j->altura), bi1 = projeta_ponto(&v_inf[i+1], j->largura, j->altura);
        preenche_triangulo2d(j, c_inf, bi0, bi1, aplica_luz(cor, 0.4f));
    }
    for (int i = 0; i < seg; i++) {
        t_ponto2d bi0 = projeta_ponto(&v_inf[i], j->largura, j->altura), bi1 = projeta_ponto(&v_inf[i+1], j->largura, j->altura);
        t_ponto2d bs0 = projeta_ponto(&v_sup[i], j->largura, j->altura), bs1 = projeta_ponto(&v_sup[i+1], j->largura, j->altura);
        float fat = 0.4f + 0.5f * (1.0f + sinf((float)i * 2.0f * pi / seg)) * 0.5f;
        preenche_triangulo2d(j, bi0, bi1, bs1, aplica_luz(cor, fat)); preenche_triangulo2d(j, bs1, bs0, bi0, aplica_luz(cor, fat));
    }
    for (int i = 0; i < seg; i++) {
        t_ponto2d bs0 = projeta_ponto(&v_sup[i], j->largura, j->altura), bs1 = projeta_ponto(&v_sup[i+1], j->largura, j->altura);
        preenche_triangulo2d(j, c_sup, bs0, bs1, aplica_luz(cor, 0.9f));
    }
}

void desenha_esfera3d(t_janela* j, t_esfera* e, int cor) {
    if (!j || !e) return;
    int fat = 20, an = 20; float pi = 3.14159265f; t_ponto3d v[21][21];

    for (int r = 0; r <= an; r++) {
        float phi = pi * (float)r / (float)an;
        for (int f = 0; f <= fat; f++) {
            float th = 2.0f * pi * (float)f / (float)fat;
            v[r][f].x = e->centro->x + e->raio * sinf(phi) * cosf(th);
            v[r][f].y = e->centro->y + e->raio * cosf(phi);
            v[r][f].z = e->centro->z + e->raio * sinf(phi) * sinf(th);
        }
    }
    for (int r = 0; r < an; r++) {
        for (int f = 0; f < fat; f++) {
            t_ponto2d p0 = projeta_ponto(&v[r][f], j->largura, j->altura), p1 = projeta_ponto(&v[r][f+1], j->largura, j->altura);
            t_ponto2d p2 = projeta_ponto(&v[r+1][f+1], j->largura, j->altura), p3 = projeta_ponto(&v[r+1][f], j->largura, j->altura);
            preenche_triangulo2d(j, p0, p1, p2, aplica_luz(cor, 1.0f - ((float)r / an) * 0.7f));
            preenche_triangulo2d(j, p2, p3, p0, aplica_luz(cor, 1.0f - ((float)r / an) * 0.7f));
        }
    }
}

// ============================================================================
// MATEMÁTICA AUXILIAR INTERNA (REVISADA)
// ============================================================================

int aplica_luz(int cor, float intensidade) {
    if (intensidade < 0.1f) intensidade = 0.1f;
    if (intensidade > 1.0f) intensidade = 1.0f;
    int r = (int)(((cor >> 16) & 0xFF) * intensidade);
    int g = (int)(((cor >> 8) & 0xFF) * intensidade);
    int b = (int)((cor & 0xFF) * intensidade);
    return (r << 16) | (g << 8) | b;
}

static float min3(float a, float b, float c) { float m = a < b ? a : b; return m < c ? m : c; }
static float max3(float a, float b, float c) { float m = a > b ? a : b; return m > c ? m : c; }
static float sinal_triangulo(t_ponto2d p1, t_ponto2d p2, t_ponto2d p3) {
    return (p1.x - p3.x) * (p2.y - p3.y) - (p2.x - p3.x) * (p1.y - p3.y);
}
static void linha_horizontal(t_janela* j, int x_inicio, int x_fim, int y, int cor) {
    for (int x = x_inicio; x <= x_fim; x++) {
        coloca_pixel(j, x, y, cor);
    }
}
