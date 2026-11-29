#include <stdio.h>
#define MAX 50

typedef int TIPOCHAVE;

typedef struct 
{
    TIPOCHAVE chave;
} Registro;

typedef struct 
{
    Registro A[MAX+1]; 
    int nroElem;
} LISTA;

