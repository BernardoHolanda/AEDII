#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "lista.h"


NoLista *listaCriarNo(int matricula, const char *nome, int idade, float salario) {
    NoLista *novo = malloc(sizeof(NoLista));
    if (novo == NULL) {
        return NULL;
    }

    novo->dados.matricula = matricula;
    strcpy(novo->dados.nome, nome);
    novo->dados.idade = idade;
    novo->dados.salario = salario;

    novo->proximo = NULL;

    return novo;
}

void listaInserirFim(NoLista **inicio, NoLista *novo) {
    if (novo == NULL) {
        fprintf(stderr, "Erro: memoria insuficiente\n");
        return;
    }

    if (*inicio == NULL) {
        *inicio = novo;
        return;
    }

    NoLista *atual = *inicio;
    while (atual->proximo != NULL) {
        atual = atual->proximo;
    }

    atual->proximo = novo;
}

void listaExibir(NoLista *inicio) {
    if (inicio == NULL) {
        printf("Nenhum funcionario cadastrado.\n");
        return;
    }

    while (inicio != NULL) {
        printf("=============================\n");
        printf("Matricula: %d\n", inicio->dados.matricula);
        printf("Nome: %s\n", inicio->dados.nome);
        printf("Idade: %d\n", inicio->dados.idade);
        printf("Salario: %.2f\n", inicio->dados.salario);
        inicio = inicio->proximo;
    }
    printf("=============================\n");
}

NoLista *listaBuscar(NoLista *inicio, int matricula) {
    while (inicio != NULL) {
        if (inicio->dados.matricula == matricula) {
            return inicio;
        }
        inicio = inicio->proximo;
    }
    return NULL;
}

int listaRemover(NoLista **inicio, int matricula) {
    NoLista *atual = *inicio;
    NoLista *anterior = NULL;

     while (atual != NULL && atual->dados.matricula != matricula) {
        anterior = atual;
        atual = atual->proximo;
    }
    if (atual == NULL) {
        return 0;
    }
    if (anterior == NULL) {
        *inicio = atual->proximo;
    }
    else {
        anterior->proximo = atual->proximo;
    }
    free(atual);
    return 1;
}

int listaContar(NoLista *inicio) {
    int total = 0;

    while (inicio != NULL) {
        total++;
        inicio = inicio->proximo;
    }
    return total;
}

NoLista *listaMaiorSalario(NoLista *inicio) {
    if (inicio == NULL) {
        return NULL;
    }

    NoLista *maior = inicio;

    while (inicio != NULL) {
        if (inicio->dados.salario > maior->dados.salario) {
            maior = inicio;
        }
        inicio = inicio->proximo;
    }
    return maior;
}

void listaLiberar(NoLista **inicio) {
    NoLista *atual = *inicio;
    while (atual != NULL) {
        NoLista *proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }
    *inicio = NULL;
}
