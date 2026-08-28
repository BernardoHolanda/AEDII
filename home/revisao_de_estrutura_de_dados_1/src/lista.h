#ifndef LISTA_H
#define LISTA_H
#include "funcionario.h"

typedef struct noLista {
    Funcionario dados;
    struct noLista *proximo;
} NoLista;

NoLista *criarNo(int matricula, const char *nome, int idade, float salario);

void inserirFim(NoLista **inicio, NoLista *novo);

void listar(NoLista *inicio);

NoLista *buscar(NoLista *inicio, int matricula);

int remover(NoLista **inicio, int matricula);

int contar(NoLista *inicio);

NoLista *maiorSalario(NoLista *inicio);

void liberar(NoLista **inicio);

#endif
