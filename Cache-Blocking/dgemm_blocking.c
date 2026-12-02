#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <x86intrin.h>

/*
 * Fase 5 - Otimizacao de Memoria (Cache Blocking / Tiling)
 * Baseado na Secao 5.15 (Figura 5.48) de Patterson & Hennessy,
 * estendendo a implementacao AVX2 + Loop Unrolling da Fase 4.
 *
 * O Makefile define UNROLL e BLOCKSIZE; valores padrao (4 e 32)
 * sao usados caso o arquivo seja compilado diretamente.
 */
#ifndef UNROLL
#define UNROLL 4
#endif

#ifndef BLOCKSIZE
#define BLOCKSIZE 32
#endif

#define DEFAULT_REPS 7

static int cmp_double(const void *a, const void *b)
{
    double da = *(const double *)a;
    double db = *(const double *)b;
    return (da > db) - (da < db);
}

/* Multiplica submatrizes (blocos) de tamanho BLOCKSIZE x BLOCKSIZE */
void do_block(size_t n, size_t si, size_t sj, size_t sk,
              const double *A, const double *B, double *C)
{
    size_t i_end = (si + BLOCKSIZE < n) ? si + BLOCKSIZE : n;
    size_t j_end = (sj + BLOCKSIZE < n) ? sj + BLOCKSIZE : n;
    size_t k_end = (sk + BLOCKSIZE < n) ? sk + BLOCKSIZE : n;

    for (size_t i = si; i < i_end; i += UNROLL * 4)
        for (size_t j = sj; j < j_end; j++)
        {
            __m256d c[UNROLL];

            for (int x = 0; x < UNROLL; x++)
                c[x] = _mm256_load_pd(C + i + x * 4 + j * n);

            for (size_t k = sk; k < k_end; k++)
            {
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

void dgemm(size_t n, const double *A, const double *B, double *C)
{
    for (size_t sj = 0; sj < n; sj += BLOCKSIZE)
        for (size_t si = 0; si < n; si += BLOCKSIZE)
            for (size_t sk = 0; sk < n; sk += BLOCKSIZE)
                do_block(n, si, sj, sk, A, B, C);
}

static int executar_benchmark(size_t n, int reps, int csv_mode)
{
    if (n % (UNROLL * 4) != 0) {
        fprintf(stderr,
                "Erro: A dimensao N (%zu) deve ser multiplo de %d para UNROLL=%d.\n",
                n, UNROLL * 4, UNROLL);
        return 1;
    }

    size_t bytes = n * n * sizeof(double);

    double *A = (double *)aligned_alloc(32, bytes);
    double *B = (double *)aligned_alloc(32, bytes);
    double *C = (double *)aligned_alloc(32, bytes);
    double *tempos = (double *)malloc((size_t)reps * sizeof(double));

    if (A == NULL || B == NULL || C == NULL || tempos == NULL) {
        fprintf(stderr, "Erro: nao foi possivel alocar as matrizes para N=%zu.\n", n);
        free(A);
        free(B);
        free(C);
        free(tempos);
        return 1;
    }

    for (size_t idx = 0; idx < n * n; idx++) {
        A[idx] = 1.0;
        B[idx] = 2.0;
    }

    for (int r = 0; r < reps; r++) {
        for (size_t idx = 0; idx < n * n; idx++)
            C[idx] = 0.0;

        struct timespec inicio, fim;
        clock_gettime(CLOCK_MONOTONIC, &inicio);
        dgemm(n, A, B, C);
        clock_gettime(CLOCK_MONOTONIC, &fim);

        tempos[r] = (fim.tv_sec - inicio.tv_sec) +
                    (fim.tv_nsec - inicio.tv_nsec) / 1e9;
    }

    /* Validacao de corretude fora da regiao cronometrada: A=1, B=2 => C=2*N */
    double esperado = 2.0 * (double)n;
    int correto = 1;
    for (size_t idx = 0; idx < n * n; idx++) {
        if (fabs(C[idx] - esperado) > 1e-6) {
            correto = 0;
            break;
        }
    }

    qsort(tempos, (size_t)reps, sizeof(double), cmp_double);
    double mediana = (reps % 2 == 1)
                         ? tempos[reps / 2]
                         : 0.5 * (tempos[reps / 2 - 1] + tempos[reps / 2]);
    double gflops = (2.0 * (double)n * (double)n * (double)n) / (mediana * 1e9);

    if (csv_mode) {
        printf("%zu,%d,%d,%d,%.9f,%.3f,%s\n",
               n, BLOCKSIZE, UNROLL, reps,
               mediana, gflops, correto ? "OK" : "ERRO");
    } else {
        printf("Tempo mediano (matriz %zu x %zu, %d reps): %.9f segundos (%.3f ms)\n",
               n, n, reps, mediana, mediana * 1000.0);
        printf("BLOCKSIZE = %d | UNROLL = %d | Desempenho: %.3f GFLOPS | Validacao: %s\n",
               BLOCKSIZE, UNROLL, gflops, correto ? "OK" : "ERRO");
    }
    fflush(stdout);

    free(A);
    free(B);
    free(C);
    free(tempos);

    return correto ? 0 : 1;
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        fprintf(stderr, "Uso:\n");
        fprintf(stderr, "  %s <dimensao_N> [repeticoes] [--csv]\n", argv[0]);
        fprintf(stderr, "  %s --livro [repeticoes]\n", argv[0]);
        fprintf(stderr, "  %s --sweep [repeticoes]\n", argv[0]);
        return 1;
    }

    if (BLOCKSIZE < UNROLL * 4 || (BLOCKSIZE % (UNROLL * 4)) != 0) {
        fprintf(stderr,
                "Erro: BLOCKSIZE (%d) deve ser multiplo de UNROLL*4 (%d).\n",
                BLOCKSIZE, UNROLL * 4);
        return 1;
    }

    if (strcmp(argv[1], "--livro") == 0) {
        int reps = DEFAULT_REPS;
        if (argc >= 3) {
            reps = atoi(argv[2]);
            if (reps <= 0) {
                fprintf(stderr, "Erro: O numero de repeticoes deve ser positivo.\n");
                return 1;
            }
        }

        const size_t tamanhos[] = {64, 320, 960, 4096};
        size_t total = sizeof(tamanhos) / sizeof(tamanhos[0]);

        printf("Tamanho_N,BLOCKSIZE,UNROLL,Reps,Tempo_Mediano_s,GFLOPS,Validacao\n");
        fflush(stdout);

        for (size_t t = 0; t < total; t++) {
            if (executar_benchmark(tamanhos[t], reps, 1) != 0)
                return 1;
        }
        return 0;
    }

    if (strcmp(argv[1], "--sweep") == 0) {
        int reps = DEFAULT_REPS;
        if (argc >= 3) {
            reps = atoi(argv[2]);
            if (reps <= 0) {
                fprintf(stderr, "Erro: O numero de repeticoes deve ser positivo.\n");
                return 1;
            }
        }

        const size_t tamanhos[] = {32, 64, 128, 256, 512, 1024, 2048, 4096};
        size_t total = sizeof(tamanhos) / sizeof(tamanhos[0]);

        printf("Tamanho_N,BLOCKSIZE,UNROLL,Reps,Tempo_Mediano_s,GFLOPS,Validacao\n");
        fflush(stdout);

        for (size_t t = 0; t < total; t++) {
            if (executar_benchmark(tamanhos[t], reps, 1) != 0)
                return 1;
        }
        return 0;
    }

    int val = atoi(argv[1]);
    if (val <= 0) {
        fprintf(stderr, "Erro: A dimensao deve ser um inteiro positivo.\n");
        return 1;
    }

    int reps = DEFAULT_REPS;
    int csv_mode = 0;

    for (int a = 2; a < argc; a++) {
        if (strcmp(argv[a], "--csv") == 0) {
            csv_mode = 1;
        } else {
            int r = atoi(argv[a]);
            if (r <= 0) {
                fprintf(stderr, "Erro: O numero de repeticoes deve ser positivo.\n");
                return 1;
            }
            reps = r;
        }
    }

    return executar_benchmark((size_t)val, reps, csv_mode);
}