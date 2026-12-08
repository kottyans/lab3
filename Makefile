CC=gcc
AR=ar
CFLAGS=-O2 -Iinclude
TARGET=lab3
SRC=house.c deque.c generator.c cli.c sort.c io.c ollama.c
SRCDIR=src
OBJDIR=build
OBJ=$(SRC:%.c=%.o)
OBJS=$(OBJ:%=$(OBJDIR)/%)
LIB=$(OBJDIR)/liblab3.a
HEADERS=include/house.h include/deque.h include/generator.h include/cli.h include/sort.h include/io.h
TESTS=test_house test_deque test_generator test_cli test_sort test_io
BENCHMARK=benchmark_sort

RMCMD=rm -f
ifeq ($(OS), Windows_NT)
    RMCMD=del /f
endif

all: $(TARGET) $(TESTS) $(BENCHMARK)

$(TARGET): $(SRCDIR)/main.c $(LIB)
	$(CC) $(CFLAGS) $^ -o $@

$(LIB): $(OBJS)
	$(AR) rcs $@ $^

$(OBJDIR)/%.o: $(SRCDIR)/%.c $(HEADERS)
	$(CC) -c $(CFLAGS) $< -o $@

$(TESTS): %: tests/%.c $(LIB)
	$(CC) $(CFLAGS) $^ -o $@

$(BENCHMARK): benchmark/benchmark.c $(LIB)
	$(CC) $(CFLAGS) $^ -o $@

clean:
	$(RMCMD) $(TARGET) $(TESTS) $(BENCHMARK) $(LIB) $(OBJS)

cleandata:
	$(RMCMD) data/*.csv data/*.txt

cleanbenchmark:
	$(RMCMD) benchmark/results.csv benchmark/graph.png

.PHONY: all clean cleandata cleanbenchmark
