#include <stdio.h>
#include "src/lista.h"


int main(void) {
    NoLista *primeiro = NULL;

    listaInserirFim(&primeiro, listaCriarNo(1001, "Aderbal Silva", 28, 1500.00f));
    listaInserirFim(&primeiro, listaCriarNo(1002, "Mariele Franco", 38, 1900.00f));
    listaInserirFim(&primeiro, listaCriarNo(1003, "Carlos Nunes", 45, 2200.00f));

    listaExibir(primeiro);
    listaLiberar(&primeiro);
    return 0;
}
