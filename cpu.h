// Includes

#include <stdarg.h>
#include "memory.h"

// Constantes

#define ORDB "+-*/" //todos los signos de las ordenes disponibles binarias
#define ORDU "oi" //todos los signos de ordenes unarias

// Tipos


// Variables

// Funciones

double tok_ana();
//analiza el token actual

double tok_exe(struct Token** tok);
//analisis de un token->devuelve el valor

int error_is();
//dice si hay error o no
