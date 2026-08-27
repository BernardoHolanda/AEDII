# AED II

Códigos da matéria em C/C++ num Dev Container (Debian + GCC 14, GDB, Valgrind).
Nada instalado na máquina.

Abra a pasta no VS Code → `F1` → **Dev Containers: Reopen in Container**.

## Rodando

Escreva os códigos em `home/` — pode organizar em subpastas por assunto.
No terminal:

```bash
make run F=hello_world   # compila e roda; F é o nome do arquivo sem extensão
make                     # compila tudo
make clean
```

`F` é só o nome: `make run F=pilha` acha `home/listas/pilha.c` sozinho, em
qualquer subpasta. Por isso, dois arquivos com o mesmo nome em pastas
diferentes conflitam — use nomes distintos.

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
