#include <stdio.h>

#define MAX 50

typedef int TIPOCHAVE;

typedef struct 
{
    TIPOCHAVE chave;
    // outros campos..
} REGISTRO;

typedef struct 
{
    REGISTRO A[MAX];
    int nroElem;
} LISTA;

void exibirLista(LISTA* l) {
    int i;
    printf("Lista: \"  ");
    for (i=0, i < l->nroElem; i++)
        printf("%i ", l->A[i].chave);
    printf("\"\n");
}

int buscaseq(LISTA* l, TIPOCHAVE ch) {
    int i = 0;
    while (i < l->nroElem)
    {
        if (ch == l->A[i].chave)
        {
            return i;
        }
        else i++;
        return -1;
    }
}
bool inserirElemLista(LISTA* l,REGISTRO reg, int i) {

    int j;
    if ((l->nroElem == MAX || (i < 0) || (i > l->nroElem)))
    {
        return false;
    }
    for (j=l->nroElem;j > i; j--)
    {
        l->A[j] = l->A[j-1];
    }
    l->A[i] = reg;
    l->nroElem++;
    return true;

}

