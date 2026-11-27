#include "cpu.h"

struct Nord* sord=NULL;
struct Nval* sval=NULL;

static struct Token* actual=NULL;

static Uchar error_signal=0;

static void error(const char*s,...) {
    va_list list;
    va_start(list,s);
    printf("ERROR: ");
    vprintf(s,list);
    va_end(list);
    error_signal=1;
}

static int chr_is_ord(char c) {
    const char* ORDSB=ORDB;
    const char* ORDSU=ORDU;
    const char* po=ORDSB;
    while(*po!=EOS) {
        if(*po++==c) return 2;
    }
    po=ORDSU;
    while(*po!=EOS) {
        if(*po++==c) return 1;
    }
    return 0;
}

static double wrd_to_num(Word w) {
    double value=0;
    sscanf(w,"%lf",&value);
    return value;
}

static double ord_bin_div(double a,double b) {
    double val=0;
    if(b!=0) val=a/b;
    else error("Can't divide by zero");
    return val;
}

static double ord_bin_exe(char c) {
    double v1=tok_ana();
    double v2=tok_ana();
    switch(c) {
        case '+':
            return v1+v2;
        case '-':
            return v1-v2;
        case '*':
            return v1*v2;
        case '/':
            return ord_bin_div(v1,v2);
        default:
            return 0;
    }
}

static double ord_uni_inv(double a) {
    double val=0;
    if(a!=0) val=1/a;
    else error("Zero doesn't has inverse");
    return val;
}

static double ord_uni_exe(char c) {
    double v1=tok_ana();
    switch(c) {
        case 'o':
            return -v1;
        case 'i':
            return ord_uni_inv(v1);
        default:
            return 0;
    }
}

static double wrd_ana(Word w) {
    Uchar len=wrd_len(w);
    Uchar type=0;
    char orden=0;
    if(len==1) {
        orden=w[0];
        if(!(type=chr_is_ord(orden))) {
            if(orden>='0' && orden<='9') type=3;
        }
    } else type=3;
    if(type==3) {
        return wrd_to_num(w);
    } else if (type==1) {
        return ord_uni_exe(orden);
    } else if (type==2) {
        return ord_bin_exe(orden);
    } else {
        error("Word %s not recognised",w);
    }   
    return 0;
}

double tok_ana() {
    //analiza el token actual
    double val=0;
    if(!error_signal) {
        Word w;
            if(tok_read(&actual,w)) {
            val=wrd_ana(w);
        };
    }
    return val;  
}

double tok_exe(struct Token** tok) {
    actual=*tok;
    return tok_ana();
}

int error_is() {
    return error_signal;
}


