# Nome do compilador
CC = gcc

# Flags de compilação (Otimização máxima, OpenMP, AVX e avisos)
CFLAGS = -O3 -fopenmp -mavx -Wall

# Nome do arquivo executável final
TARGET = dgemm_openmp

# Nome do seu arquivo fonte em C (altere se o seu tiver outro nome)
SRC = dgemm_fase6.c

# Regra principal
all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

# Regra para limpar os arquivos compilados (útil para recomeçar os testes)
clean:
	rm -f $(TARGET)