#include "sort.h"
#include "comparator.h"

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    house_t *first = house_create("PIK", "Center", HOUSE_PANEL, 1990, true, false, 50, 5, 45.5);
    house_t *second = house_create("LSR", "Center", HOUSE_BRICK, 2020, true, false, 80, 10, 60.5);

    if (first == NULL || second == NULL)
    {
        fputs("House creation failed\n", stderr);

        house_destroy(first);
        house_destroy(second);

        return EXIT_FAILURE;
    }

    if (compare_year_asc(first, second) >= 0 ||
        compare_year_asc(second, first) <= 0 ||
        compare_year_asc(first, first) != 0 ||
        compare_year_desc(first, second) <= 0 ||
        compare_year_desc(second, first) >= 0 ||
        compare_year_desc(first, first) != 0)
    {
        fputs("Comparation failed\n", stderr);

        house_destroy(first);
        house_destroy(second);

        return EXIT_FAILURE;
    }

    house_destroy(first);
    house_destroy(second);

    deque_t *deque = deque_create();

    if (deque == NULL)
    {
        fputs("Deque creation failed\n", stderr);
        return EXIT_FAILURE;
    }

    if (cocktail_sort(NULL, compare_year_asc) ||
        cocktail_sort(deque, NULL) ||
        !cocktail_sort(deque, compare_year_asc) ||
        deque_size(deque) != 0)
    {
        fputs("Empty deque sorting failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    house_t *third = house_create("LSR", "Center", HOUSE_BRICK, 2020, true, false, 80, 10, 60.5);

    if (third == NULL)
    {
        fputs("House creation failed\n", stderr);

        deque_destroy(deque);

        return EXIT_FAILURE;
    }

    if (!deque_push_back(deque, third))
    {
        fputs("House pushing failed\n", stderr);

        deque_destroy(deque);
        house_destroy(third);

        return EXIT_FAILURE;
    }

    if (!cocktail_sort(deque, compare_year_asc) ||
        deque_size(deque) != 1 ||
        third != deque_get_house(deque_begin(deque)))
    {
        fputs("One element sorting failed\n", stderr);

        deque_destroy(deque);

        return EXIT_FAILURE;
    }

    deque_clear(deque);

    unsigned short years[] = {2005, 1990, 2020, 1980, 2010};
    unsigned short sorted_years[] = {1980, 1990, 2005, 2010, 2020};
    size_t size = sizeof(years) / sizeof(years[0]);

    for (size_t i = 0; i < size; i++)
    {
        house_t *house = house_create("PIK", "Center", HOUSE_PANEL, years[i], true, false, 50, 5, 45.5);

        if (house == NULL || !deque_push_back(deque, house))
        {
            fputs("House adding failed\n", stderr);
            house_destroy(house);
            deque_destroy(deque);
            return EXIT_FAILURE;
        }
    }

    if (!cocktail_sort(deque, compare_year_asc) ||
        deque_size(deque) != size)
    {
        fputs("Ascending sorting failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    node_t *current = deque_begin(deque);

    for (size_t i = 0; i < size; i++)
    {
        if (current == NULL ||
            house_get_year(deque_get_house(current)) != sorted_years[i])
        {
            fputs("Wrong ascending order\n", stderr);
            deque_destroy(deque);
            return EXIT_FAILURE;
        }

        current = deque_next(current);
    }

    if (!cocktail_sort(deque, compare_year_desc) ||
        deque_size(deque) != size)
    {
        fputs("Descending sorting failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    current = deque_begin(deque);

    for (size_t i = 0; i < size; i++)
    {
        if (current == NULL ||
            house_get_year(deque_get_house(current)) != sorted_years[size - 1 - i])
        {
            fputs("Wrong descending order\n", stderr);
            deque_destroy(deque);
            return EXIT_FAILURE;
        }

        current = deque_next(current);
    }

    if (!cocktail_sort(deque, compare_year_desc) ||
        deque_size(deque) != size)
    {
        fputs("Sorted deque test failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    current = deque_begin(deque);

    for (size_t i = 0; i < size; i++)
    {
        if (current == NULL ||
            house_get_year(deque_get_house(current)) != sorted_years[size - 1 - i])
        {
            fputs("Sorted deque order changed\n", stderr);
            deque_destroy(deque);
            return EXIT_FAILURE;
        }

        current = deque_next(current);
    }

    deque_clear(deque);

    house_t *houses[3];

    for (size_t i = 0; i < 3; i++)
    {
        houses[i] = house_create("PIK", "Center", HOUSE_PANEL, 2000, true, false, 50, 5, 45.5);

        if (houses[i] == NULL || !deque_push_back(deque, houses[i]))
        {
            fputs("House adding failed\n", stderr);
            house_destroy(houses[i]);
            deque_destroy(deque);
            return EXIT_FAILURE;
        }
    }

    if (!cocktail_sort(deque, compare_year_asc) ||
        deque_size(deque) != 3)
    {
        fputs("Equal years sorting failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    current = deque_begin(deque);

    for (size_t i = 0; i < 3; i++)
    {
        if (current == NULL ||
            deque_get_house(current) != houses[i])
        {
            fputs("Equal houses order changed\n", stderr);
            deque_destroy(deque);
            return EXIT_FAILURE;
        }

        current = deque_next(current);
    }

    deque_clear(deque);

    unsigned short two_years[] = {2020, 1990};

    for (size_t i = 0; i < 2; i++)
    {
        house_t *house = house_create("LSR", "Center", HOUSE_BRICK, two_years[i], true, false, 80, 10, 60.5);

        if (house == NULL || !deque_push_back(deque, house))
        {
            fputs("House adding failed\n", stderr);
            house_destroy(house);
            deque_destroy(deque);
            return EXIT_FAILURE;
        }
    }

    if (!cocktail_sort(deque, compare_year_asc) ||
        deque_size(deque) != 2 ||
        house_get_year(deque_get_house(deque_begin(deque))) != 1990 ||
        house_get_year(deque_get_house(deque_end(deque))) != 2020)
    {
        fputs("Two elements sorting failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    deque_destroy(deque);

    puts("All sorting tests passed");

    return EXIT_SUCCESS;
}
