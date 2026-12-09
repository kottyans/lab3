#include "house.h"
#include "deque.h"
#include "generator.h"
#include "sort.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define REPEATS 10
#define BATCH 5
#define SEED 42
#define COCKTAIL_MAX 4000

typedef bool (*sort_func_t)(deque_t *, compare_func_t);

static deque_t *create_data(size_t count)
{
    deque_t *deque = deque_create();

    if (deque == NULL || !generate_data(deque, count))
    {
        deque_destroy(deque);
        return NULL;
    }

    return deque;
}

static bool measure_time(const deque_t *data, sort_func_t sort, double *sort_time)
{
    deque_t *copies[BATCH];

    for (int i = 0; i < BATCH; i++)
    {
        copies[i] = deque_clone(data);
        if (copies[i] == NULL)
        {
            for (int j = 0; j < i; j++)
            {
                deque_destroy(copies[j]);
            }
            return false;
        }
    }

    bool result = true;
    clock_t start = clock();

    for (int i = 0; i < BATCH; i++)
    {
        if (!sort(copies[i], house_compare_asc))
        {
            result = false;
            break;
        }
    }

    clock_t end = clock();

    for (int i = 0; i < BATCH; i++)
    {
        deque_destroy(copies[i]);
    }

    if (!result || start == (clock_t)-1 || end == (clock_t)-1 || end < start)
    {
        return false;
    }

    *sort_time = (double)(end - start) / CLOCKS_PER_SEC / BATCH;
    return true;
}

static bool run_size(size_t count, const char *name, sort_func_t sort)
{
    srand(SEED + (unsigned int)count);
    deque_t *same = create_data(count);

    if (same == NULL)
    {
        return false;
    }

    for (int run = 1; run <= REPEATS; run++)
    {
        deque_t *random = create_data(count);
        double same_time;
        double random_time;

        if (random == NULL || !measure_time(same, sort, &same_time) || !measure_time(random, sort, &random_time))
        {
            deque_destroy(random);
            deque_destroy(same);
            return false;
        }

        printf("%s,%zu,same,%d,%d,%.9f,%.12f\n", name, count, run, BATCH, same_time, 1.0 / CLOCKS_PER_SEC);
        printf("%s,%zu,random,%d,%d,%.9f,%.12f\n", name, count, run, BATCH, random_time, 1.0 / CLOCKS_PER_SEC);
        deque_destroy(random);
    }

    deque_destroy(same);
    return true;
}

int main(void)
{
    size_t sizes[] = {100, 250, 500, 1000, 2000, 4000, 8000, 16000, 32000};

    puts("Sort,Size,Mode,Run,Batch,Time,Tick");

    for (size_t i = 0; i < sizeof(sizes) / sizeof(sizes[0]); i++)
    {
        if ((sizes[i] <= COCKTAIL_MAX && !run_size(sizes[i], "Cocktail", cocktail_sort)) || !run_size(sizes[i], "Quick", quick_sort))
        {
            fputs("Measure failed\n", stderr);
            return EXIT_FAILURE;
        }
    }

    return EXIT_SUCCESS;
}
