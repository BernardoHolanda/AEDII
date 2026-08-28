#ifndef LISTA_H
#define LISTA_H
#include "funcionario.h"

typedef struct noLista {
    Funcionario dados;
    struct noLista *proximo;
} NoLista;

NoLista *listaCriarNo(int matricula, const char *nome, int idade, float salario);

void listaInserirFim(NoLista **inicio, NoLista *novo);

void listaExibir(NoLista *inicio);

NoLista *listaBuscar(NoLista *inicio, int matricula);

int listaRemover(NoLista **inicio, int matricula);

int listaContar(NoLista *inicio);

NoLista *listaMaiorSalario(NoLista *inicio);

void listaLiberar(NoLista **inicio);

#endif
