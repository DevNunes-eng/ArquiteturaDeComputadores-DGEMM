#include <omp.h>
#include <stdio.h>
#include <stdlib.h>

#define BLOCKSIZE 32 

// Função otimizada (Ordem i-k-j para explorar a localidade espacial/Stride-1)
void do_block(int n, int si, int sj, int sk, double* A, double* B, double* C) {
    for (int i = si; i < si + BLOCKSIZE && i < n; ++i) {
        for (int k = sk; k < sk + BLOCKSIZE && k < n; ++k) {
            double aik = A[i*n + k]; // Carrega para o registrador
            for (int j = sj; j < sj + BLOCKSIZE && j < n; ++j) {
                // Acesso contíguo na memória (passo de 1 em 1)
                C[i*n + j] += aik * B[k*n + j];
            }
        }
    }
}

// Função principal paralelizada
void dgemm(int n, double* A, double* B, double* C) {
    // Agendamento estático para evitar overhead do Sistema Operacional
    #pragma omp parallel for schedule(static)
    for (int sj = 0; sj < n; sj += BLOCKSIZE) {
        for (int si = 0; si < n; si += BLOCKSIZE) {
            for (int sk = 0; sk < n; sk += BLOCKSIZE) {
                do_block(n, si, sj, sk, A, B, C);
            }
        }
    }
}

int main() {
    int tamanhos[] = {32, 64, 128, 256, 512, 1024, 2048, 4096, 8192}; 
    int num_tamanhos = 9;
    int threads_teste[] = {1, 2, 4, 8}; 
    int num_cenarios_threads = 4;

    printf("Tamanho_N,Threads,Tempo_Segundos,GFLOPS\n");

    for (int s = 0; s < num_tamanhos; s++) {
        int n = tamanhos[s];
        
        double *A = (double*)malloc(n * n * sizeof(double));
        double *B = (double*)malloc(n * n * sizeof(double));
        double *C = (double*)malloc(n * n * sizeof(double));

        for (int i = 0; i < n * n; i++) {
            A[i] = 1.0; 
            B[i] = 2.0; 
        }

        for (int t = 0; t < num_cenarios_threads; t++) {
            int num_threads = threads_teste[t];
            omp_set_num_threads(num_threads);

            for (int i = 0; i < n * n; i++) C[i] = 0.0;

            double start_time = omp_get_wtime();
            dgemm(n, A, B, C); 
            double end_time = omp_get_wtime();

            double tempo_execucao = end_time - start_time;
            double gflops = (2.0 * (double)n * (double)n * (double)n) / (tempo_execucao * 1e9);

            printf("%d,%d,%f,%f\n", n, num_threads, tempo_execucao, gflops);
        }

        free(A);
        free(B);
        free(C);
    }
    return 0;
}