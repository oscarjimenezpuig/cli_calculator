#include "memory.h"

Memory memory;
static double* pmemory=NULL;

void mem_set(double v) {
    if(!pmemory) {
        pmemory=memory;
        while(pmemory!=memory+MEMDIM) *pmemory++=0;
        pmemory=memory;
    }
    if(pmemory==memory+MEMDIM) pmemory=memory;
    *pmemory++=v;
}

double mem_get(Uchar p) {
    if(p>=1 && p<=MEMDIM) return memory[p-1];
    else return 0;
}

static void num_prt(double v) {
    char snum[128];
    sprintf(snum,"%lf",v);
    char* psnum=snum;
    Uchar decimal=0;
    while(*psnum!=EOS) {
        if(*psnum=='.') decimal=1;
        psnum++;
    }
    if(decimal) {
        psnum--;
        while(*psnum=='0' && *psnum=='.') {
            *psnum=EOS;
            if(*psnum=='.') break;
            else psnum--;
        }
    }
    printf("%s",snum);
}           

static void mem_pos_prt(double* pmem) {
    double val=*(pmem-1);
    printf("$%03li ",pmem-memory+1);
    num_prt(val);
    printf("\n");
}

void mem_lst_prt() {
    if(pmemory) {
        mem_pos_prt(pmemory-1);
    }
}

void mem_prt() {
    if(pmemory) {
        double* p=memory;
        while(p!=pmemory) {
            mem_pos_prt(p++);
        }
    }
}



