# Nome do executável final
TARGET = dgemm_app

# Arquivos fonte e objetos
SRCS = DGEMMSubword.c
OBJS = $(SRCS:.c=.o)

# Compilador C
CC = gcc

# Flags de compilação:
# -Wall -Wextra : Avisos para detectar erros
# -O3           : Otimização máxima do compilador
# -mavx2        : Habilita intrínsecos AVX2 (_mm256_*)
# -mfma         : Habilita instruções FMA (Fused Multiply-Add), muito usadas com AVX
CFLAGS = -Wall -Wextra -O3 -mavx2 -mfma

# Regra principal
all: $(TARGET)

# Como gerar o executável a partir dos objetos
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# Como compilar .c em .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Limpeza de arquivos gerados
clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean