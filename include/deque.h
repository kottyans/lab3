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

house_t *deque_take_front(deque_t *deque);
house_t *deque_take_back(deque_t *deque);
const house_t *deque_front(const deque_t *deque);
const house_t *deque_back(const deque_t *deque);
deque_t *deque_clone(const deque_t *deque);

size_t deque_size(const deque_t *deque);

typedef struct Node node_t;

node_t *deque_begin(const deque_t *deque);
node_t *deque_end(const deque_t *deque);

node_t *deque_next(const node_t *node);
node_t *deque_prev(const node_t *node);

const house_t *deque_get_house(const node_t *node);

node_t *deque_get(const deque_t *deque, size_t index);

bool deque_swap(node_t *first, node_t *second);

bool deque_insert(deque_t *deque, house_t *house, size_t index);
bool deque_remove(deque_t *deque, size_t index);

void deque_clear(deque_t *deque);

deque_t *deque_from_array(house_t *const *array, size_t size);
house_t **deque_to_array(const deque_t *deque);

bool deque_move_end(deque_t *source, deque_t *target, bool from_front, bool to_front);
bool deque_swap_ends(deque_t *first, deque_t *second, bool first_front, bool second_front);
