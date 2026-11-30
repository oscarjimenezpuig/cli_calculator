#include "cpu.h"

#define CLEN 80

#define CLR system("clear")

void clc_header() {
    printf("\033[1mCALCULATOR\n\033[0m");
    printf("2026 OJP\n");
    for(Uchar c=0;c<CLEN;c++) printf("=");
    printf("\n");
}

void clc_beg_prt() {
    CLR;
    clc_header();
    mem_prt();
}

void clc_prc() {
    const char* SEP="([{}]),";
    Sentence snt;
    printf("< ");
    snt_in(snt);
    const char* psep=SEP;
    while(*psep!=EOS) {
        snt_swp(snt,' ',*psep++);
    }
    struct Token* tok=snt_sep(snt);
    double val=tok_exe(&tok);
    if(!error_signal && !no_mem_signal) {
        mem_set(val);
    } else if(!no_mem_signal){
        getchar();
        error_signal=0;
    } else {
        CLR;
        no_mem_signal=0;
    }
    clc_beg_prt();
}

int main() {
    clc_beg_prt();
    while(!quit_signal) {
        clc_prc();
    }
    CLR;
    return 0;
}

