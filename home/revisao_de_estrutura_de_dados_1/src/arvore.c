#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "arvore.h"


static int alturaGuardada(NoArvore *no) {
    if (no == NULL) {
        return 0;
    }
    return no->altura;
}

static int maiorInt(int a, int b) {
    return (a > b) ? a : b;
}

static void atualizarAltura(NoArvore *no) {
    no->altura = 1 + maiorInt(alturaGuardada(no->esquerda),
                              alturaGuardada(no->direita));
}

static int fatorBalanceamento(NoArvore *no) {
    if (no == NULL) {
        return 0;
    }
    return alturaGuardada(no->esquerda) - alturaGuardada(no->direita);
}

static NoArvore *rotacaoDireita(NoArvore *no) {
    NoArvore *nova = no->esquerda;

    no->esquerda = nova->direita;
    nova->direita = no;

    atualizarAltura(no);
    atualizarAltura(nova);

    return nova;
}

static NoArvore *rotacaoEsquerda(NoArvore *no) {
    NoArvore *nova = no->direita;

    no->direita = nova->esquerda;
    nova->esquerda = no;

    atualizarAltura(no);
    atualizarAltura(nova);

    return nova;
}

static NoArvore *rebalancear(NoArvore *no) {
    atualizarAltura(no);

    int fator = fatorBalanceamento(no);

    if (fator > 1) {
        if (fatorBalanceamento(no->esquerda) < 0) {
            no->esquerda = rotacaoEsquerda(no->esquerda);
        }
        return rotacaoDireita(no);
    }

    if (fator < -1) {
        if (fatorBalanceamento(no->direita) > 0) {
            no->direita = rotacaoDireita(no->direita);
        }
        return rotacaoEsquerda(no);
    }

    return no;
}

static NoArvore *menorNo(NoArvore *no) {
    while (no->esquerda != NULL) {
        no = no->esquerda;
    }
    return no;
}

NoArvore *arvoreCriarNo(int matricula, const char *nome, int idade, float salario) {
    NoArvore *novo = malloc(sizeof(NoArvore));
    if (novo == NULL) {
        return NULL;
    }

    novo->dados.matricula = matricula;
    strcpy(novo->dados.nome, nome);
    novo->dados.idade = idade;
    novo->dados.salario = salario;

    novo->esquerda = NULL;
    novo->direita = NULL;
    novo->altura = 1;

    return novo;
}

NoArvore *arvoreInserir(NoArvore *raiz, NoArvore *novo) {
    if (novo == NULL) {
        fprintf(stderr, "Erro: memoria insuficiente\n");
        return raiz;
    }

    if (raiz == NULL) {
        return novo;
    }

    if (novo->dados.matricula < raiz->dados.matricula) {
        raiz->esquerda = arvoreInserir(raiz->esquerda, novo);
    }
    else if (novo->dados.matricula > raiz->dados.matricula) {
        raiz->direita = arvoreInserir(raiz->direita, novo);
    }
    else {

        free(novo);
        return raiz;
    }

    return rebalancear(raiz);
}

NoArvore *arvoreBuscar(NoArvore *raiz, int matricula) {
    while (raiz != NULL) {
        if (matricula == raiz->dados.matricula) {
            return raiz;
        }

        if (matricula < raiz->dados.matricula) {
            raiz = raiz->esquerda;
        }
        else {
            raiz = raiz->direita;
        }
    }

    return NULL;
}

NoArvore *arvoreRemover(NoArvore *raiz, int matricula, int *removido) {
    if (raiz == NULL) {
        return NULL;
    }

    if (matricula < raiz->dados.matricula) {
        raiz->esquerda = arvoreRemover(raiz->esquerda, matricula, removido);
    }
    else if (matricula > raiz->dados.matricula) {
        raiz->direita = arvoreRemover(raiz->direita, matricula, removido);
    }
    else {
        *removido = 1;

        if (raiz->esquerda == NULL || raiz->direita == NULL) {
            NoArvore *filho = (raiz->esquerda != NULL) ? raiz->esquerda
                                                       : raiz->direita;
            free(raiz);
            return filho;
        }

        NoArvore *sucessor = menorNo(raiz->direita);
        raiz->dados = sucessor->dados;

        int descartado = 0;
        raiz->direita = arvoreRemover(raiz->direita,
                                      sucessor->dados.matricula,
                                      &descartado);
    }

    return rebalancear(raiz);
}

static void emOrdemRec(NoArvore *raiz) {
    if (raiz == NULL) {
        return;
    }
    emOrdemRec(raiz->esquerda);
    funcionarioExibirLinha(&raiz->dados);
    emOrdemRec(raiz->direita);
}

static void preOrdemRec(NoArvore *raiz) {
    if (raiz == NULL) {
        return;
    }
    funcionarioExibirLinha(&raiz->dados);
    preOrdemRec(raiz->esquerda);
    preOrdemRec(raiz->direita);
}

static void posOrdemRec(NoArvore *raiz) {
    if (raiz == NULL) {
        return;
    }
    posOrdemRec(raiz->esquerda);
    posOrdemRec(raiz->direita);
    funcionarioExibirLinha(&raiz->dados);
}

void arvoreEmOrdem(NoArvore *raiz) {
    if (raiz == NULL) {
        printf("Arvore vazia.\n");
        return;
    }
    emOrdemRec(raiz);
}

void arvorePreOrdem(NoArvore *raiz) {
    if (raiz == NULL) {
        printf("Arvore vazia.\n");
        return;
    }
    preOrdemRec(raiz);
}

void arvorePosOrdem(NoArvore *raiz) {
    if (raiz == NULL) {
        printf("Arvore vazia.\n");
        return;
    }
    posOrdemRec(raiz);
}

int arvoreAltura(NoArvore *raiz) {
    if (raiz == NULL) {
        return 0;
    }
    return 1 + maiorInt(arvoreAltura(raiz->esquerda),
                        arvoreAltura(raiz->direita));
}

int arvoreContarFolhas(NoArvore *raiz) {
    if (raiz == NULL) {
        return 0;
    }

    if (raiz->esquerda == NULL && raiz->direita == NULL) {
        return 1;
    }

    return arvoreContarFolhas(raiz->esquerda) + arvoreContarFolhas(raiz->direita);
}

static void liberarRec(NoArvore *raiz) {
    if (raiz == NULL) {
        return;
    }
    liberarRec(raiz->esquerda);
    liberarRec(raiz->direita);
    free(raiz);
}

void arvoreLiberar(NoArvore **raiz) {
    liberarRec(*raiz);
    *raiz = NULL;
}
