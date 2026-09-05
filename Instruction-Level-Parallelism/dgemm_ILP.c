#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <x86intrin.h>

/*
 * Fator de desenrolamento do laço.
 * Para a investigação, testar os valores 1, 2, 4 e 8.
 */
/* O Makefile define UNROLL; 4 e usado caso o arquivo seja compilado diretamente. */
#ifndef UNROLL
#define UNROLL 4
#endif

/* UNROLL acumuladores independentes e i avanca UNROLL 4 */
void dgemm(size_t n, double *A, double *B, double *C)
{
    for (size_t i = 0; i < n; i += UNROLL * 4)
        for (size_t j = 0; j < n; j++)
        {
            /* Um registrador AVX para cada grupo de quatro elementos de C. */
            __m256d c[UNROLL];

            for (int x = 0; x < UNROLL; x++)
                c[x] = _mm256_load_pd(C + i + x * 4 + j * n);

            for (size_t k = 0; k < n; k++)
            {
                /* O mesmo elemento de B e usado pelos UNROLL acumuladores. */
                __m256d b = _mm256_broadcast_sd(B + k + j * n);

                for (int x = 0; x < UNROLL; x++)
                    c[x] = _mm256_add_pd(
                        c[x],
                        _mm256_mul_pd(
                            _mm256_load_pd(A + i + x * 4 + k * n),
                            b));
            }

            for (int x = 0; x < UNROLL; x++)
                _mm256_store_pd(C + i + x * 4 + j * n, c[x]);
        }
}

int main(int argc, char *argv[])
{
    size_t n;

    if (argc > 1) {
        int val = atoi(argv[1]);

        if (val <= 0) {
            fprintf(stderr, "Erro: A dimensao deve ser um inteiro positivo.\n");
            return 1;
        }

        n = (size_t)val;
    }
    else {
        fprintf(stderr, "Insira um argumento\n");
        return 1;
    }

    /* Cada passo do laço i processa UNROLL vetores AVX de quatro doubles. */
    if (n % (UNROLL * 4) != 0) {
        fprintf(stderr,
                "Erro: A dimensao deve ser multiplo de %d para UNROLL=%d.\n",
                UNROLL * 4,
                UNROLL);
        return 1;
    }

    size_t bytes = n * n * sizeof(double);

    double *A = (double *)aligned_alloc(32, bytes);
    double *B = (double *)aligned_alloc(32, bytes);
    double *C = (double *)aligned_alloc(32, bytes);

    if (A == NULL || B == NULL || C == NULL) {
        fprintf(stderr, "Erro: nao foi possivel alocar as matrizes.\n");
        free(A);
        free(B);
        free(C);
        return 1;
    }

    for (size_t i = 0; i < n * n; i++) {
        A[i] = 1.0;
        B[i] = 2.0;
        C[i] = 0.0;
    }

    struct timespec inicio, fim;

    clock_gettime(CLOCK_MONOTONIC, &inicio);
    dgemm(n, A, B, C);
    clock_gettime(CLOCK_MONOTONIC, &fim);

    double tempo_execucao = (fim.tv_sec - inicio.tv_sec) +
                             (fim.tv_nsec - inicio.tv_nsec) / 1e9;
    double gflops = (2.0 * n * n * n) / (tempo_execucao * 1e9);

    printf("Tempo de execucao (matriz %lu x %lu): %.9f segundos (%.3f ms)\n",
           n, n, tempo_execucao, tempo_execucao * 1000.0);
    printf("UNROLL = %d | Desempenho: %.3f GFLOPS\n", UNROLL, gflops);

    free(A);
    free(B);
    free(C);

    return 0;
}
