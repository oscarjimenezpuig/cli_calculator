#include "cpu.h"

void clc_prc() {
    const char* SEP="([{}])";
    Sentence snt;
    printf("< ");
    snt_in(snt);
    const char* psep=SEP;
    while(*psep!=EOS) {
        snt_swp(snt,' ',*psep++);
    }
    struct Token* tok=snt_sep(snt);
    double val=tok_exe(&tok);
    if(!error_is()) {
        mem_set(val);
    }
    system("clear");
    mem_prt();
}

int main() {
    system("clear");
    while(1) {
        clc_prc();
    }
    return 0;
}

