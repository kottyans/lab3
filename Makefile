CC=gcc
CFLAGS=-O2 -Iinclude
TARGET=test_deque

SRCS=src/house.c src/deque.c tests/test_deque.c

RMCMD=rm -f
ifeq ($(OS), Windows_NT)
	RMCMD=del /f
endif

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $^ -o $@

clean:
	$(RMCMD) $(TARGET)

.PHONY: all clean