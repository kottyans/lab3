#pragma once

#include "house.h"

#include <stdlib.h>
#include <stdbool.h>

typedef struct Deque deque_t;

deque_t *deque_create(void);
void deque_destroy(deque_t *deque);

bool deque_push_front(deque_t *deque, house_t *house);
bool deque_push_back(deque_t *deque, house_t *house);

bool deque_pop_front(deque_t *deque);
bool deque_pop_back(deque_t *deque);

size_t deque_size(const deque_t *deque);