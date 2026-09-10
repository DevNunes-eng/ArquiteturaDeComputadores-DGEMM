# Fase 4 - Instruction-Level Parallelism
## Execução

```sh
make UNROLL=4
./dgemm_ilp 1024
```

O argumento é `N`, que deve ser múltiplo de `4 * UNROLL`. O programa mede
somente o kernel. A saída inclui o tempo e os GFLOPS.
`UNROLL=1` é a referência AVX. Em `UNROLL=4`, há quatro cadeias independentes de load-multiply-add, permitindo sobreposição no núcleo superscalar.