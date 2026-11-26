#include "entrada.h"

char* snt_in(Sentence s) {
    char* p=s;
    char c=0;
    while((c=getchar())!=EOL) {
        *p++=c;
    }
    *p=EOS;
    return s;
}

Uchar snt_swp(Sentence s,char d,char o) {
    Uchar chg=0;
    char* ps=s;
    while(*ps!=EOS) {
        if(*ps++==o) {
            *ps=d;
            ++chg;
        }
    }
    return chg;
}

static char* snt_wrd(char* p,Word w) {
    if(*p==EOS) return NULL;
    else {
        char* pw=w;
        while(*p!=EOT && *p!=EOS && pw-w<WORDS-1) {
            *pw++=*p++;
        }
        *pw=EOS;
        if(*p!=EOS) return ++p;
        else return p;
    }
}

static Uchar wrd_cpy(Word d,Word o) {
    char* pd=d;
    char* po=o;
    while(*po!=EOS) {
        *pd++=*po++;
    }
    *pd=EOS;
    return pd-d;
}

struct Token* snt_sep(Sentence s) {
    struct Token* root=NULL;
    struct Token* last=NULL;
    char* p=s;
    Word w;
    while((p=snt_wrd(p,w))) {
        if(*w!=EOT) {
            struct Token* nt=malloc(sizeof(struct Token));
            if(nt) {
                nt->nxt=NULL;
                wrd_cpy(nt->word,w);
                if(!root) root=nt;
                else last->nxt=nt;
                last=nt;
            }
        }
    }
    return root;
}

void tok_del(struct Token** t) {
    if(t && *t) {
        tok_del(&((*t)->nxt));
        free(*t);
        *t=NULL;
    }
}

int tok_read(struct Token** t,Word w) {
    if(t && *t) {
        struct Token* ta=*t;
        *t=ta->nxt;
        wrd_cpy(w,ta->word);
        free(ta);
        return 1;
    }
    return 0;
}

Uchar wrd_len(Word w) {
    char* pw=w;
    while(*pw!=EOS) pw++;
    return pw-w;
}

//Prueba

int main() {
    Sentence s;
    snt_in(s);
    struct Token* tok=snt_sep(s);
    Word w;
    while(tok_read(&tok,w)) {
        printf("%s\n",w);
    }
    return 0;
}
