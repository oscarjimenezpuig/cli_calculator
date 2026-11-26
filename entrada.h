// Includes

#include <stdio.h>
#include <stdlib.h>

// Constantes

#define EOS '\0'
#define EOT ' '
#define EOL '\n'

#define WORDS 16
#define SENTS (WORDS*16)

// Tipos

typedef char Word[WORDS]; //palabras tienen longitud 16
typedef char Sentence[SENTS]; //frase tiene longitud 64

typedef unsigned char Uchar;
typedef unsigned short Ushort;
typedef unsigned int Uint;


struct Token {
    Word word;
    struct Token* nxt;
};

// Funciones

char* snt_in(Sentence snt);
//se entre una frase por teclado

Uchar snt_swp(Sentence snt,char d,char o);
//cada vez que encontremos el caracter o lo sustituiremos por el caracter c

struct Token* snt_sep(Sentence snt);
//se separa una frase en tokens por espacios (los tokens deben contener palabras)

void tok_del(struct Token** token);
//eliminamos el token;

int tok_read(struct Token** token, Word word);
//extrae todas las palabras del token, devuelve 0 si no hay mas

Uchar wrd_len(Word word);
//calcula longitud de palabra





