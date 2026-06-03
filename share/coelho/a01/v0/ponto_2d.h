#ifndef PONTO_H
#define PONTO_H

// Defining the alias for the struct safely
typedef struct ponto Ponto;

// Allocates and creates a new point
Ponto* ponto_cria(float x, float y);

// Frees the memory allocated for the point
void ponto_libera(Ponto* p);

// Retrieves the coordinates via pointers (returns 1 if success, 0 if null)
int ponto_acessa(Ponto* p, float* x, float* y);

// Assigns new coordinates to the point (returns 1 if success, 0 if null)
int ponto_atribui(Ponto* p, float x, float y);

// Calculates the Euclidean distance between two points
float ponto_distancia(Ponto* p1, Ponto* p2);

#endif
