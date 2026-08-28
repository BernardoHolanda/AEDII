#include <stdio.h>
#include "funcionario.h"

void funcionarioExibir(const Funcionario *dados) {
    printf("Matricula: %d\n", dados->matricula);
    printf("Nome: %s\n", dados->nome);
    printf("Idade: %d\n", dados->idade);
    printf("Salario: %.2f\n", dados->salario);
}

void funcionarioExibirLinha(const Funcionario *dados) {
    printf("[%d] %-20s idade %2d   salario %8.2f\n",
           dados->matricula, dados->nome, dados->idade, dados->salario);
}
