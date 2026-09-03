#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Implementação ingênua (naive) de DGEMM baseada no livro COD */
void dgemm (int n, double* A, double* B, double* C)
{
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            double cij = C[i+j*n]; /* cij = C[i][j] */
            for(int k = 0; k < n; k++) {
                cij += A[i+k*n] * B[k+j*n]; /* cij += A[i][k]*B[k][j] */
            }
            C[i+j*n] = cij; /* C[i][j] = cij */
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
    else {
        fprintf(stderr, "Uso: ./programa <dimensao_da_matriz>\n");
        return 1;
    }

    size_t bytes = n * n * sizeof(double);

    // Alocação padrão, já que não usaremos vetorização
    double* A = (double*) malloc(bytes);
    double* B = (double*) malloc(bytes);
    double* C = (double*) malloc(bytes);

    if (A == NULL || B == NULL || C == NULL) {
        fprintf(stderr, "Erro: Falha na alocacao de memoria.\n");
        return 1;
    }

    // Inicialização das matrizes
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

    printf("Tempo de execucao (matriz %lu x %lu) : %.9f segundos (%.3f ms)\n",
           n, n, tempo_execucao, tempo_execucao * 1000.0);

    free(A);
    free(B);
    free(C);

    return 0;
}