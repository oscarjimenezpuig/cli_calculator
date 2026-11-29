// Includes

#include <stdarg.h>
#include <math.h>
#include "memory.h"

// Constantes

#define ORDB "+-*/^" //todos los signos de las ordenes disponibles binarias
#define ORDU "oi$sctSCT" //todos los signos de ordenes unarias
#define ORDZ "q" //todas aquellas operaciones que no necesitan valores
                    
//TODO Poner todas las operaciones disponibles y hacer una orden help

// Tipos


// Variables

extern Uchar error_signal;
extern Uchar quit_signal;
extern Uchar no_mem_signal;

// Funciones

double tok_ana();
//analiza el token actual

double tok_exe(struct Token** tok);
//analisis de un token->devuelve el valor
