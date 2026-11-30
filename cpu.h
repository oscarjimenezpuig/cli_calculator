// Includes

#include <stdarg.h>
#include <math.h>
#include "memory.h"

// Constantes

#define ORDB "+-*/^" //todos los signos de las ordenes disponibles binarias
#define ORDU "oi$sctSCTgr" //todos los signos de ordenes unarias
#define ORDZ "QPEX" //todas aquellas operaciones que no necesitan valores

#define PI 3.141592653590
#define EULER 2.718281828459
                    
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
