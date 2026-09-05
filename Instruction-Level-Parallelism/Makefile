
TARGET = dgemm_ilp

SRCS = dgemm_ILP.c
OBJS = $(SRCS:.c=.o)

CC = gcc
CFLAGS = -Wall -Wextra -O3 -mavx2 -mfma
UNROLL ?= 4
CPPFLAGS = -DUNROLL=$(UNROLL)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
