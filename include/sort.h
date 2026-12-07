#pragma once

#include "deque.h"

typedef int (*compare_func_t)(const house_t *, const house_t *);

bool cocktail_sort(deque_t *deque, compare_func_t compare);
bool quick_sort(deque_t *deque, compare_func_t compare);