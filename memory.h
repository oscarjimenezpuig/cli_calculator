// Includes

#include "entrada.h"

// Constantes

#define MEMDIM 128 //dimension de la memoria

// Tipos

typedef double Memory[MEMDIM];

// Variables

extern Memory memory;

// Funciones

void mem_clr();
//borra toda la memoria

void mem_set(double val);
//inserta un valor en la posicion de memoria

double mem_get(Uchar pos);
//la posicion tiene que ser mayor que 1 (que corresponde a 0)

void mem_lst_prt();
//imprime la ultima posicion de memoria

void mem_prt();
//imprime todas las posiciones de memoria
