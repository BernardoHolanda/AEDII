#ifndef ARVORE_H
#define ARVORE_H
#include "funcionario.h"


typedef struct noArvore {
    Funcionario dados;
    int altura;
    struct noArvore *esquerda;
    struct noArvore *direita;
} NoArvore;

NoArvore *arvoreCriarNo(int matricula, const char *nome, int idade, float salario);

NoArvore *arvoreInserir(NoArvore *raiz, NoArvore *novo);

NoArvore *arvoreRemover(NoArvore *raiz, int matricula, int *removido);

NoArvore *arvoreBuscar(NoArvore *raiz, int matricula);

void arvoreEmOrdem(NoArvore *raiz);

void arvorePreOrdem(NoArvore *raiz);

void arvorePosOrdem(NoArvore *raiz);

int arvoreAltura(NoArvore *raiz);

int arvoreContarFolhas(NoArvore *raiz);

void arvoreLiberar(NoArvore **raiz);

#endif
