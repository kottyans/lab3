#pragma once

#include "deque.h"

#include <stdio.h>

bool io_write_csv(FILE *file, const deque_t *deqeue);
bool io_read_csv(FILE *file, deque_t *deqeue);
bool io_print_table(FILE *file, const deque_t *deqeue);
