# Fase 6: Multiprocessamento com OpenMP (DGEMM)

Este diretório contém a implementação e os testes da Fase 6 do projeto de Arquitetura de Computadores. O objetivo desta etapa é aplicar o paralelismo em nível de *thread* ao algoritmo de multiplicação de matrizes (DGEMM) utilizando a API OpenMP.

A paralelização foi focada no laço de repetição mais externo, utilizando a diretiva `#pragma omp parallel for schedule(static)` para distribuir a carga de trabalho de forma equilibrada entre os múltiplos núcleos físicos do processador.

---

## 🛠️ Pré-requisitos

Para compilar e rodar os testes de multiprocessamento, você precisará de:
* Um ambiente Linux (nativo ou via WSL no Windows).
* Compilador **GCC** com suporte à biblioteca OpenMP (`libgomp`).

---

## ⚙️ Como Compilar

Este diretório utiliza um `Makefile` para simplificar a compilação e garantir a correta vinculação da flag `-fopenmp`, essencial para o funcionamento das *threads*.

Abra o terminal nesta pasta e digite:
```bash
make