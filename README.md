# Otimização do Algoritmo de Multiplicação de Matrizes (DGEMM)

**Universidade Federal do Rio de Janeiro (UFRJ)**  
**Escola Politécnica – Departamento de Engenharia Eletrônica e de Computação (DEL)**  
**Disciplina:** Arquitetura de Computadores  
**Professor:** Diego Leonel Cadette Dutra

---

## 📋 Sobre o Projeto

Este repositório reúne os códigos-fonte, scripts de benchmark e resultados experimentais referentes à **Atividade Prática DGEMM** (*Double-Precision General Matrix Multiply*).

O objetivo do estudo é investigar o impacto das técnicas de otimização apresentadas nas seções *"Going Faster"* (*Computer Organization and Design* – Patterson & Hennessy), partindo de uma implementação de alto nível em Python e evoluindo até versões em C ajustadas à microarquitetura do processador.

---

## 🚀 Fases de Otimização Investigadas

1. **Fase 1 – Baseline em Python (`Python/`):** Implementação ingênua de referência para avaliar o custo de execução interpretada, alocação dinâmica e o impacto do GIL (*Global Interpreter Lock*).
2. **Fase 2 – Baseline em C (`Default C/`):** Transição para linguagem compilada com manipulação direta de memória e acesso sequencial sem otimizações vetoriais.
3. **Fase 3 – Subword Parallelism (`Subword-Parallelism/`):** Vetorização explícita com intrínsecos **AVX2** (`__m256d`, `_mm256_add_pd`, `_mm256_mul_pd`, `_mm256_broadcast_sd`), operando sobre 4 valores `double` (256 bits) simultaneamente e exigindo alinhamento de memória (`aligned_alloc(32, ...)`).
4. **Fase 4 – Instruction-Level Parallelism (`Instruction-Level-Parallelism/`):** Desenrolamento de laços (*Loop Unrolling* com fatores $U \in \{1, 2, 4, 8\}$) utilizando acumuladores vetoriais independentes para explorar a execução fora de ordem (*Out-of-Order*) e mitigar dependências de dados.
5. **Fase 5 – Localidade de Cache e Blocking (`Cache-Blocking/`):** Divisão das matrizes em sub-blocos (`BLOCKSIZE`) sobre o kernel vetorizado com **AVX2 + FMA** e *Loop Unrolling* da Fase 4, maximizando o reaproveitamento de dados nas caches L1 e L2 (incluindo replicação da Figura 5.49 do livro e varredura de `BLOCKSIZE`).
6. **Fase 6 – Multiprocessamento Simétrico (`MultipleProcessors/`):** Paralelização multicore utilizando **OpenMP** (`#pragma omp parallel for schedule(static)`) combinada com blocagem (`BLOCKSIZE = 32`) e ordem de laços `i-k-j` (*stride-1*), além de análise de afinidade de threads (`OMP_PROC_BIND=close`).

---

## 💻 Ambiente de Testes

Os experimentos documentados no relatório foram executados na seguinte plataforma:

- **Processador (CPU):** AMD Ryzen 5 5600G with Radeon Graphics
- **Núcleos / Threads:** 6 Cores / 12 Threads
- **Hierarquia de Cache:** L1 total: 192 KB | L2 total: 3 MB
- **Sistema Operacional:** Ubuntu 24.04.2 LTS
- **Compilador:** GCC 13.3.0 (`-O3 -mavx2 -mfma -fopenmp`)

---

                   # Documentação geral do projeto
