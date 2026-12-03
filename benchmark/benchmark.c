#include "house.h"
#include "deque.h"
#include "generator.h"
#include "sort.h"
#include "comparator.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_SIZE 1000
#define MAX_SIZE 10000
#define SIZE_STEP 1000
#define REPEATS 10

static bool measure_time(size_t count, double *sort_time)
{
    if (sort_time == NULL || count == 0)
    {
        return false;
    }

    deque_t *deque = deque_create();

    if (deque == NULL)
    {
        return false;
    }

    if (!generate_data(deque, count))
    {
        deque_destroy(deque);
        return false;
    }

    clock_t start = clock();

    bool result = cocktail_sort(deque, compare_year_asc);

    clock_t end = clock();

    if (!result || start == (clock_t)-1 || end == (clock_t)-1)
    {
        deque_destroy(deque);
        return false;
    }

    *sort_time = (double)(end - start) / CLOCKS_PER_SEC;

    deque_destroy(deque);

    return true;
}

int main(void)
{
    srand((unsigned int)time(NULL));

    puts("Size,Run,Time");

    for (size_t count = MIN_SIZE; count <= MAX_SIZE; count += SIZE_STEP)
    {
        for (int run = 1; run <= REPEATS; run++)
        {
            double sort_time;

            if (!measure_time(count, &sort_time))
            {
                fputs("Measure failed\n", stderr);
                return EXIT_FAILURE;
            }

            printf("%zu,%d,%.9f\n", count, run, sort_time);
        }
    }

    return EXIT_SUCCESS;
}