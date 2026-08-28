#include <stdio.h>
#include "src/lista.h"


int main(void) {
    NoLista *primeiro = NULL;

    inserirFim(&primeiro, criarNo(1001, "Aderbal Silva", 28, 1500.00f));
    inserirFim(&primeiro, criarNo(1002, "Mariele Franco", 38, 1900.00f));
    inserirFim(&primeiro, criarNo(1003, "Carlos Nunes", 45, 2200.00f));

    listar(primeiro);
    liberar(&primeiro);
    return 0;
}
