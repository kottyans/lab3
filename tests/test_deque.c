#include "deque.h"
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    deque_t *deque = deque_create();

    if (deque == NULL)
    {
        fputs("Deque creation failed\n", stderr);
        return EXIT_FAILURE;
    }

    if (deque_size(deque) != 0)
    {
        fputs("New deque is not empty\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    house_t *house1 = house_create(
        "Developer A",
        "District A",
        HOUSE_PANEL,
        1995,
        true,
        false,
        120,
        9,
        55.5);

    house_t *house2 = house_create(
        "Developer B",
        "District B",
        HOUSE_BRICK,
        2010,
        true,
        true,
        80,
        5,
        72.3);

    if (house1 == NULL)
    {
        fputs("House creation failed\n", stderr);
        if (house2 != NULL)
        {
            house_destroy(house2);
        }
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    if (house2 == NULL)
    {
        fputs("House creation failed\n", stderr);
        if (house1 != NULL)
        {
            house_destroy(house1);
        }
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    if (!deque_push_back(deque, house1))
    {
        fputs("Pushing failed\n", stderr);
        house_destroy(house1);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    if (!deque_push_front(deque, house2))
    {
        fputs("Pushing failed\n", stderr);
        house_destroy(house2);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    if (deque_push_back(deque, house1))
    {
        fputs("Deque already has this house\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    if (deque_size(deque) != 2)
    {
        fputs("Pushing failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    if (!deque_pop_back(deque))
    {
        fputs("Popping failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    if (deque_size(deque) != 1)
    {
        fputs("Popping failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    if (!deque_pop_front(deque))
    {
        fputs("Popping failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    if (deque_size(deque) != 0)
    {
        fputs("Popping failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    if (deque_pop_front(deque))
    {
        fputs("Popping failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    if (deque_pop_back(deque))
    {
        fputs("Popping failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    deque_destroy(deque);

    puts("All tests passed");
    return EXIT_SUCCESS;
}