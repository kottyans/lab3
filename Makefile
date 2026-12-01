CC=gcc
CFLAGS=-O2 -Iinclude

TEST_DEQUE=test_deque
TEST_GENERATOR=test_generator
TEST_CLI=test_cli

DEQUE_SRCS=src/house.c src/deque.c tests/test_deque.c
GENERATOR_SRCS=src/house.c src/generator.c tests/test_generator.c
CLI_SRCS=src/cli.c tests/test_cli.c

RMCMD=rm -f
ifeq ($(OS), Windows_NT)
    RMCMD=del /f
endif

all: $(TEST_DEQUE) $(TEST_GENERATOR) $(TEST_CLI)

$(TEST_DEQUE): $(DEQUE_SRCS)
	$(CC) $(CFLAGS) $^ -o $@

$(TEST_GENERATOR): $(GENERATOR_SRCS)
	$(CC) $(CFLAGS) $^ -o $@

$(TEST_CLI): $(CLI_SRCS)
	$(CC) $(CFLAGS) $^ -o $@

clean:
	$(RMCMD) $(TEST_DEQUE) $(TEST_GENERATOR) $(TEST_CLI)

.PHONY: all clean