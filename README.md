# AED II

Códigos da matéria em C/C++ num Dev Container (Debian + GCC 14, GDB, Valgrind).
Nada instalado na máquina.

Abra a pasta no VS Code → `F1` → **Dev Containers: Reopen in Container**.

## Rodando

Escreva os códigos em `home/`. Há dois formatos, e o `make` reconhece os dois:

```bash
make run F=hello_world   # home/hello_world.c        -> um arquivo só
make run F=trabalho1     # home/trabalho1/**/*.c     -> linka a pasta inteira
make clean
```

`F` é o nome do arquivo (sem extensão) ou o nome da pasta. No formato de pasta,
todo `.c` de dentro dela entra no mesmo programa — inclusive os de `src/` — e
um deles precisa ter a `main()`.

A compilação liga `-Wall -Wextra` e sanitizers, que apontam estouro de vetor e
uso depois do `free` na linha exata, com número de linha, em vez de virar
segfault intermitente.

## Depurando

```bash
gdb ./bin/pilha            # breakpoint, passo a passo
valgrind ./bin/pilha       # caçar vazamento de memória
```

No gdb, use `ASAN_OPTIONS=detect_leaks=0 gdb ./bin/pilha` — o detector de
vazamento não roda sob o gdb e mataria a sessão.
