CC=gcc
CFLAGS=-O2 -Iinclude

TEST_HOUSE=test_house
TEST_DEQUE=test_deque
TEST_GENERATOR=test_generator
TEST_CLI=test_cli
TEST_SORT=test_sort
TEST_IO=test_io
TARGET=lab3
BENCHMARK=benchmark_sort

HOUSE_SRCS=src/house.c tests/test_house.c
DEQUE_SRCS=src/house.c src/deque.c tests/test_deque.c
GENERATOR_SRCS=src/house.c src/generator.c tests/test_generator.c src/deque.c
CLI_SRCS=src/cli.c tests/test_cli.c
SORT_SRCS=src/house.c src/deque.c src/sort.c tests/test_sort.c
IO_SRCS=src/house.c src/deque.c src/io.c tests/test_io.c
MAIN_SRCS=src/main.c src/ollama.c src/house.c src/deque.c src/generator.c src/cli.c src/sort.c src/io.c
BENCHMARK_SRCS=src/house.c src/deque.c src/generator.c src/sort.c benchmark/benchmark.c

RMCMD=rm -f
ifeq ($(OS), Windows_NT)
    RMCMD=del /f
endif

all: $(TEST_HOUSE) $(TEST_DEQUE) $(TEST_GENERATOR) $(TEST_CLI) $(TEST_SORT) $(TEST_IO) $(TARGET) $(BENCHMARK)

$(TEST_HOUSE): $(HOUSE_SRCS)
	$(CC) $(CFLAGS) $^ -o $@

$(TEST_DEQUE): $(DEQUE_SRCS)
	$(CC) $(CFLAGS) $^ -o $@

$(TEST_GENERATOR): $(GENERATOR_SRCS)
	$(CC) $(CFLAGS) $^ -o $@

$(TEST_CLI): $(CLI_SRCS)
	$(CC) $(CFLAGS) $^ -o $@

$(TEST_SORT): $(SORT_SRCS)
	$(CC) $(CFLAGS) $^ -o $@

$(TEST_IO): $(IO_SRCS)
	$(CC) $(CFLAGS) $^ -o $@

$(TARGET): $(MAIN_SRCS)
	$(CC) $(CFLAGS) $^ -o $@

$(BENCHMARK): $(BENCHMARK_SRCS)
	$(CC) $(CFLAGS) $^ -o $@

clean:
	$(RMCMD) $(TEST_HOUSE) $(TEST_DEQUE) $(TEST_GENERATOR) $(TEST_CLI) $(TEST_SORT) $(TEST_IO) $(TARGET) $(BENCHMARK)

cleandata:
	$(RMCMD) data/*.csv data/*.txt

cleanbenchmark:
	$(RMCMD) benchmark/results.csv benchmark/graph.png

.PHONY: all clean cleandata cleanbenchmark
