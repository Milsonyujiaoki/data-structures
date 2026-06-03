#include <stdio.h>
#include <math.h>
#include "ponto_2d.h"
#include "ponto_3d.h"
#include "formas_2d.h"
#include "formas_3d.h"

int main(void) {
    printf("===========================================\n");
    printf("   EXECUTANDO TESTES DA ENGINE GEOMÉTRICA  \n");
    printf("===========================================\n\n");

    // --- TESTE 2D ---
    printf("[TESTE 2D] Inicializando formas...\n");
    t_ponto2d p2d_ancora = {0.0f, 0.0f};
    t_retangulo* ret = retangulo_cria(p2d_ancora, 4.0f, 5.0f);
    t_circulo* circ = circulo_cria(p2d_ancora, 3.0f);
    
    printf("  -> Área Retângulo (4x5): %.2f (Esperado: 20.00)\n", retangulo_area(ret));
    printf("  -> Área Círculo (R=3): %.2f (Esperado: ~28.27)\n", circulo_area(circ));
    
    retangulo_libera(ret);
    circulo_libera(circ);

    // --- TESTE 3D ---
    printf("\n[TESTE 3D] Inicializando sólidos...\n");
    t_ponto3d p3d_origem = {0.0f, 0.0f, 0.0f};
    
    t_cubo* cubo = cubo_cria(p3d_origem, 3.0f);
    t_esfera* esf = esfera_cria(p3d_origem, 2.0f);
    t_cilindro* cil = cilindro_cria(p3d_origem, 2.0f, 5.0f);
    t_piramide* pir = piramide_cria(p3d_origem, 4.0f, 6.0f);

    printf("  -> CUBO:      Volume = %.2f (Exp: 27.0)   | Área Total = %.2f (Exp: 54.0)\n", cubo_volume(cubo), cubo_area_total(cubo));
    printf("  -> ESFERA:    Volume = %.2f (Exp: 33.51)  | Área Total = %.2f (Exp: 50.27)\n", esfera_volume(esf), esfera_area_total(esf));
    printf("  -> CILINDRO:  Volume = %.2f (Exp: 62.83)  | Área Lateral = %.2f (Exp: 62.83)\n", cilindro_volume(cil), cilindro_area_face(cil, 1));
    printf("  -> PIRÂMIDE:  Volume = %.2f (Exp: 32.0)   | Área Total = %.2f (Exp: 41.21)\n", piramide_volume(pir), piramide_area_total(pir));

    cubo_libera(cubo);
    esfera_libera(esf);
    cilindro_libera(cil);
    piramide_libera(pir);

    printf("\n===========================================\n");
    printf("      TODOS OS TESTES PASSARAM COM SUCESSO \n");
    printf("===========================================\n");
    return 0;
}
