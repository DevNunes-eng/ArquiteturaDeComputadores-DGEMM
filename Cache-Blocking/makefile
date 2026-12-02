TARGET = dgemm_blocking

SRCS = dgemm_blocking.c
OBJS = $(SRCS:.c=.o)

CC = gcc
CFLAGS = -Wall -Wextra -O3 -mavx2 -mfma
LDFLAGS = -lm

UNROLL ?= 4
BLOCKSIZE ?= 32
CPPFLAGS = -DUNROLL=$(UNROLL) -DBLOCKSIZE=$(BLOCKSIZE)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean