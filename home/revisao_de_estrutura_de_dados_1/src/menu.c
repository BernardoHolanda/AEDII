#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "menu.h"
#include "lista.h"
#include "arvore.h"


static int lerLinha(char *destino, size_t tamanho) {
    if (fgets(destino, (int)tamanho, stdin) == NULL) {
        return 0;
    }

    char *quebra = strchr(destino, '\n');
    if (quebra != NULL) {
        *quebra = '\0';
    }
    else {

        int caractere;
        while ((caractere = getchar()) != '\n' && caractere != EOF) {
            continue;
        }
    }

    return 1;
}

static int lerInteiro(const char *rotulo, int *destino) {
    char linha[64];
    char sobra;

    printf("%s", rotulo);
    if (!lerLinha(linha, sizeof(linha))) {
        return 0;
    }

    if (sscanf(linha, "%d %c", destino, &sobra) != 1) {
        printf("Valor invalido. Digite um numero inteiro.\n");
        return 0;
    }

    return 1;
}

static int lerReal(const char *rotulo, float *destino) {
    char linha[64];
    char sobra;

    printf("%s", rotulo);
    if (!lerLinha(linha, sizeof(linha))) {
        return 0;
    }

    char *virgula = strchr(linha, ',');
    if (virgula != NULL) {
        *virgula = '.';
    }

    if (sscanf(linha, "%f %c", destino, &sobra) != 1) {
        printf("Valor invalido. Digite um numero.\n");
        return 0;
    }

    return 1;
}

static int lerTexto(const char *rotulo, char *destino, size_t tamanho) {
    printf("%s", rotulo);
    if (!lerLinha(destino, tamanho)) {
        return 0;
    }

    if (destino[0] == '\0') {
        printf("O texto nao pode ficar em branco.\n");
        return 0;
    }

    return 1;
}

static void cadastrar(NoLista **lista, NoArvore **raiz) {
    int matricula;
    int idade;
    float salario;
    char nome[101];

    if (!lerInteiro("Matricula: ", &matricula)) {
        return;
    }

    if (matricula <= 0) {
        printf("A matricula deve ser um numero positivo.\n");
        return;
    }

    if (listaBuscar(*lista, matricula) != NULL) {
        printf("Matricula %d ja cadastrada.\n", matricula);
        return;
    }

    if (!lerTexto("Nome: ", nome, sizeof(nome))) {
        return;
    }

    if (!lerInteiro("Idade: ", &idade)) {
        return;
    }

    if (idade <= 0 || idade > 120) {
        printf("Idade fora da faixa aceita (1 a 120).\n");
        return;
    }

    if (!lerReal("Salario: ", &salario)) {
        return;
    }

    if (salario < 0.0f) {
        printf("O salario nao pode ser negativo.\n");
        return;
    }

    NoLista *entradaLista = listaCriarNo(matricula, nome, idade, salario);
    NoArvore *entradaArvore = arvoreCriarNo(matricula, nome, idade, salario);

    if (entradaLista == NULL || entradaArvore == NULL) {
        fprintf(stderr, "Erro: memoria insuficiente\n");
        free(entradaLista);
        free(entradaArvore);
        return;
    }

    listaInserirFim(lista, entradaLista);
    *raiz = arvoreInserir(*raiz, entradaArvore);

    printf("Funcionario %d cadastrado nas duas estruturas.\n", matricula);
}

static void buscarNaLista(NoLista *lista) {
    int matricula;

    if (!lerInteiro("Matricula procurada: ", &matricula)) {
        return;
    }

    NoLista *achado = listaBuscar(lista, matricula);
    if (achado == NULL) {
        printf("Matricula %d nao encontrada na lista.\n", matricula);
        return;
    }

    printf("=============================\n");
    funcionarioExibir(&achado->dados);
    printf("=============================\n");
}

static void buscarNaArvore(NoArvore *raiz) {
    int matricula;

    if (!lerInteiro("Matricula procurada: ", &matricula)) {
        return;
    }

    NoArvore *achado = arvoreBuscar(raiz, matricula);
    if (achado == NULL) {
        printf("Matricula %d nao encontrada na arvore.\n", matricula);
        return;
    }

    printf("=============================\n");
    funcionarioExibir(&achado->dados);
    printf("=============================\n");
}

static void remover(NoLista **lista, NoArvore **raiz) {
    int matricula;

    if (!lerInteiro("Matricula a remover: ", &matricula)) {
        return;
    }

    int removidoDaArvore = 0;
    *raiz = arvoreRemover(*raiz, matricula, &removidoDaArvore);

    int removidoDaLista = listaRemover(lista, matricula);

    if (removidoDaLista || removidoDaArvore) {
        printf("Funcionario %d removido.\n", matricula);
    }
    else {
        printf("Matricula %d nao encontrada.\n", matricula);
    }
}

static void exibirQuantidade(NoLista *lista) {
    printf("Funcionarios cadastrados: %d\n", listaContar(lista));
}

static void exibirMaiorSalario(NoLista *lista) {
    NoLista *maior = listaMaiorSalario(lista);

    if (maior == NULL) {
        printf("Nenhum funcionario cadastrado.\n");
        return;
    }

    printf("Maior salario do cadastro:\n");
    printf("=============================\n");
    funcionarioExibir(&maior->dados);
    printf("=============================\n");
}

static void cadastrarIniciais(NoLista **lista, NoArvore **raiz) {
    static const Funcionario iniciais[] = {
        {1005, "Aderbal Silva",   28, 1500.00f},
        {1002, "Mariele Franco",  38, 1900.00f},
        {1008, "Carlos Nunes",    45, 2200.00f},
        {1001, "Joana Prado",     31, 3100.00f},
        {1004, "Rafael Amorim",   26, 1750.50f},
        {1007, "Beatriz Lemos",   52, 4300.00f},
        {1010, "Diego Martins",   35, 2650.00f},
        {1003, "Helena Vasques",  41, 5200.75f},
        {1006, "Tiago Ferreira",  29, 1980.00f},
        {1009, "Larissa Coelho",  47, 3875.25f}
    };

    const int total = (int) (sizeof(iniciais) / sizeof(iniciais[0]));

    for (int i = 0; i < total; i++) {
        NoLista *entradaLista = listaCriarNo(iniciais[i].matricula,
                                             iniciais[i].nome,
                                             iniciais[i].idade,
                                             iniciais[i].salario);
        NoArvore *entradaArvore = arvoreCriarNo(iniciais[i].matricula,
                                                iniciais[i].nome,
                                                iniciais[i].idade,
                                                iniciais[i].salario);

        if (entradaLista == NULL || entradaArvore == NULL) {
            fprintf(stderr, "Erro: memoria insuficiente na carga inicial\n");
            free(entradaLista);
            free(entradaArvore);
            return;
        }

        listaInserirFim(lista, entradaLista);
        *raiz = arvoreInserir(*raiz, entradaArvore);
    }

    printf("%d funcionarios carregados no cadastro inicial.\n", total);
}

static void exibirOpcoes(void) {
    printf("\n");
    printf("========== CADASTRO DE FUNCIONARIOS ==========\n");
    printf("--- Lista encadeada ---\n");
    printf(" 1 - Cadastrar funcionario\n");
    printf(" 2 - Listar todos\n");
    printf(" 3 - Buscar por matricula\n");
    printf(" 4 - Remover por matricula\n");
    printf(" 5 - Quantidade cadastrada\n");
    printf(" 6 - Maior salario\n");
    printf("--- Arvore binaria de busca (AVL) ---\n");
    printf(" 7 - Buscar por matricula\n");
    printf(" 8 - Percurso em ordem\n");
    printf(" 9 - Percurso pre-ordem\n");
    printf("10 - Percurso pos-ordem\n");
    printf("11 - Altura da arvore\n");
    printf("12 - Contar folhas\n");
    printf("----------------------------------------------\n");
    printf(" 0 - Sair\n");
}

void menuExecutar(void) {
    NoLista *lista = NULL;
    NoArvore *raiz = NULL;
    int opcao;

    cadastrarIniciais(&lista, &raiz);

    for (;;) {
        exibirOpcoes();

        if (!lerInteiro("Opcao: ", &opcao)) {
            if (feof(stdin)) {
                printf("\nEntrada encerrada.\n");
                break;
            }
            continue;
        }

        printf("\n");

        switch (opcao) {
            case 1:  cadastrar(&lista, &raiz);
                break;
            case 2:  listaExibir(lista);
                break;
            case 3:  buscarNaLista(lista);
                break;
            case 4:  remover(&lista, &raiz);
                break;
            case 5:  exibirQuantidade(lista);
                break;
            case 6:  exibirMaiorSalario(lista);
                break;
            case 7:  buscarNaArvore(raiz);
                break;
            case 8:  arvoreEmOrdem(raiz);
                break;
            case 9:  arvorePreOrdem(raiz);
                break;
            case 10: arvorePosOrdem(raiz);
                break;
            case 11: printf("Altura da arvore: %d\n", arvoreAltura(raiz));
                break;
            case 12: printf("Folhas na arvore: %d\n", arvoreContarFolhas(raiz));
                break;
            case 0:  printf("Encerrando.\n");
                break;
            default: printf("Opcao inexistente.\n");
                break;
        }

        if (opcao == 0) {
            break;
        }
    }
    listaLiberar(&lista);
    arvoreLiberar(&raiz);
}
