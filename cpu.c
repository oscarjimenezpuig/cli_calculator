#include "cpu.h"

struct Nord* sord=NULL;
struct Nval* sval=NULL;

static struct Token* actual=NULL;

Uchar error_signal=0;
Uchar quit_signal=0;
Uchar no_mem_signal=0;

static void error(const char*s,...) {
    va_list list;
    va_start(list,s);
    printf("ERROR: ");
    vprintf(s,list);
    va_end(list);
    error_signal=1;
    printf("\n");
}

static int chr_is_ord(char c) {
    const char* ORDSB=ORDB;
    const char* ORDSU=ORDU;
    const char* ORDSZ=ORDZ;
    const char* po=ORDSB;
    while(*po!=EOS) {
        if(*po++==c) return 2;
    }
    po=ORDSU;
    while(*po!=EOS) {
        if(*po++==c) return 1;
    }
    po=ORDSZ;
    while(*po!=EOS) {
        if(*po++==c) return 3;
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
        case '^':
            return pow(v1,v2);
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

static double ord_uni_tan(double v1) {
    double val=0;
    double c=cos(v1);
    if(c==0) error("This tangent doesn't exist");
    else {
        double s=sin(v1);
        val=s/c;
    }
    return val;
}

static double ord_uni_arc(char c,double v) {
    if(v>=-1 &&  v<=1) {
        if(c=='S') return asin(v);
        else return acos(v);
    } else if(c=='S') error("This arcsin doesn't exist");
    else error("This arccos doesn't exist");
    return 0;
}

static double ord_uni_exe(char c) {
    double v1=tok_ana();
    switch(c) {
        case 'o':
            return -v1;
        case 'i':
            return ord_uni_inv(v1);
        case '$':
            return mem_get((Uchar)(v1));
        case 's':
            return sin(v1);
        case 'c':
            return cos(v1);
        case 't':
            return ord_uni_tan(v1);
        case 'S':
        case 'C':
            return ord_uni_arc(c,v1);
        case 'T':
            return atan(v1);
        case 'g':
            return (180.0*v1/PI);
        case 'r':
            return (PI*v1/180.0);
        default:
            return 0;
    }
    //TODO Programar logaritmos
}

static double ord_zero_exe(char c) {
    switch(c) {
        case 'Q':
            quit_signal=1;
            no_mem_signal=1;
            return 0;
        case 'P':
            return PI;
        case 'E':
            return EULER;
        case 'X':
            mem_clr();
            no_mem_signal=1;
            return 0;
        default:
            return 0;
    };
}

static double wrd_ana(Word w) {
    Uchar len=wrd_len(w);
    Uchar type=0;
    char orden=0;
    if(len==1) {
        orden=w[0];
        if(!(type=chr_is_ord(orden))) {
            if(orden>='0' && orden<='9') type=4;
        }
    } else type=4;
    if(type==4) {
        return wrd_to_num(w);
    } else if (type==1) {
        return ord_uni_exe(orden);
    } else if (type==2) {
        return ord_bin_exe(orden);
    } else if (type==3) {
        return ord_zero_exe(orden);
    } else {
        error("Word <%s> not recognised",w);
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
