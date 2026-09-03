#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <x86intrin.h>

    void dgemm (size_t n, double* A, double* B, double* C)
    {
        for ( size_t i = 0; i < n; i+=4 )
            for ( size_t j = 0; j < n; j++ ) 
            {
                __m256d c0 = _mm256_load_pd(C+i+j*n); 
                for( size_t k = 0; k < n; k++ )
                {
                    c0 = _mm256_add_pd(c0,
                    _mm256_mul_pd(_mm256_load_pd(A+i+k*n), 
                    _mm256_broadcast_sd(B+k+j*n)));
                    _mm256_store_pd(C+i+j*n, c0);
                }
            }
    }

    int main(int argc, char* argv[]) {

    size_t n; 

    if (argc > 1) {
        int val = atoi(argv[1]);
        if (val <= 0) {
            fprintf(stderr, "Erro: A dimensao deve ser um inteiro positivo.\n");
            return 1;
        }
        n = (size_t)val;
    }
    else
    {
        fprintf(stderr, "Insira um argumento\n");
        return 1;
    }

    // Verificação da restrição AVX2 para double
    if (n % 4 != 0) {
        fprintf(stderr, "Erro: A dimensao deve ser multiplo de 4 para o kernel AVX2.\n");
        return 1;
    }

    size_t bytes = n * n * sizeof(double);

    double* A = (double*) aligned_alloc(32, bytes);
    double* B = (double*) aligned_alloc(32, bytes);
    double* C = (double*) aligned_alloc(32, bytes);

    for (size_t i = 0; i < (n*n); i++) {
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

                            clock_gettime(CLOCK_MONOTONIC, &inicio);

    printf("Tempo de execucao (matriz %lu x %lu) : %.9f segundos (%.3f ms)\n", 
           n, n, tempo_execucao, tempo_execucao * 1000.0);

    free(A);
    free(B);
    free(C);

    return 0;
}