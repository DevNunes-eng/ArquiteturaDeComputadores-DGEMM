# Fase 6: Multiprocessamento com OpenMP (DGEMM)

Este diretório contém a implementação e os testes da Fase 6 do projeto de Arquitetura de Computadores. O objetivo desta etapa é aplicar o paralelismo em nível de *thread* ao algoritmo de multiplicação de matrizes (DGEMM) utilizando a API OpenMP.

A paralelização foi focada no laço de repetição mais externo, utilizando a diretiva `#pragma omp parallel for schedule(static)` para distribuir a carga de trabalho de forma equilibrada entre os múltiplos núcleos físicos do processador.

---

## 🛠️ Pré-requisitos

* Um ambiente **Linux** (nativo ou via WSL no Windows).
* Compilador **GCC** com suporte à biblioteca OpenMP (`libgomp`).

---

## 📋 Passo a Passo para Compilação e Execução

Siga os comandos abaixo na ordem em que aparecem no seu terminal Linux/WSL para compilar, rodar todos os testes e salvar os arquivos `.csv` para o relatório:

```bash
# PASSO 1: Abrir o diretório do projeto no terminal
cd caminho/para/fase6

# PASSO 2: Compilar o código
make

# (Opcional) Caso não tenha o utilitário 'make' instalado, compile manualmente:
# gcc -O3 -fopenmp dgemm_openmp.c -o dgemm_openmp

# PASSO 3: Executar o teste padrão e salvar os resultados em CSV
./dgemm_openmp > resultados_padrao.csv

# PASSO 4: Executar o teste com travamento de threads (Thread Binding ativado)
export OMP_PLACES=cores
export OMP_PROC_BIND=close
./dgemm_openmp > resultados_com_binding.csv

# PASSO 5: Executar o teste com o controle devolvido ao Sistema Operacional
export OMP_PROC_BIND=false
./dgemm_openmp > resultados_sem_binding.csv

# PASSO 6: Limpar as variáveis de ambiente criadas no terminal
unset OMP_NUM_THREADS OMP_PROC_BIND OMP_PLACES

```
## O que anotar?
Overhead em Matrizes Pequenas ($N = 64$): Observe como utilizar 8 threads pode ser mais lento do que 1 thread. O tempo gasto pelo SO para criar e sincronizar as threads supera o tempo do cálculo aritmético.Speedup em Matrizes Grandes ($N = 2048$): O alto volume de cálculos compensa o custo inicial do OpenMP, gerando grande redução de tempo e ganho em GFLOPS.Efeito do Binding: Compare os tempos de $N=2048$ entre resultados_com_binding.csv e resultados_sem_binding.csv. Deixar o escalonador do SO livre costuma vencer o travamento devido à prevenção do superaquecimento dos núcleos (Thermal Throttling).