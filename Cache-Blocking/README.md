# Fase 5 - Otimizacao de Memoria (Cache Blocking)

Implementacao do algoritmo DGEMM com **Cache Blocking (Tiling)** sobre o kernel vetorizado com **AVX2 + FMA** e **Loop Unrolling** da Fase 4, seguindo a Secao 5.15 (Figura 5.48) de *Computer Organization and Design* (Patterson & Hennessy).

## Compilacao

```text
make clean && make UNROLL=4 BLOCKSIZE=32