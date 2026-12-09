#pragma once

#include "house.h"
#include "deque.h"

house_t *generate_house(void);
bool generate_data(deque_t *deque, size_t count);
bool generate_ai_data(deque_t *deque, size_t count);

bool generate_ai_data_with_runner(deque_t *deque, size_t count, int (*run)(const char *));
