#ifndef FUNCIONARIO_H
#define FUNCIONARIO_H

typedef struct funcionario {
    int matricula;
    char nome[101];
    int idade;
    float salario;
} Funcionario;

void funcionarioExibir(const Funcionario *dados);

void funcionarioExibirLinha(const Funcionario *dados);

#endif
