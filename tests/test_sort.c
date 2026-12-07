#include "sort.h"

#include <stdio.h>
#include <stdlib.h>

static bool test_quick_order(const unsigned short *years, const unsigned short *expected, size_t size, compare_func_t compare)
{
    deque_t *deque = deque_create();

    if (deque == NULL)
    {
        return false;
    }

    for (size_t i = 0; i < size; i++)
    {
        house_t *house = house_create("PIK", "Center", HOUSE_PANEL, years[i], true, false, 50, 5, 45.5);

        if (house == NULL || !deque_push_back(deque, house))
        {
            house_destroy(house);
            deque_destroy(deque);
            return false;
        }
    }

    bool passed = quick_sort(deque, compare);
    passed = passed && deque_size(deque) == size;

    for (size_t i = 0; passed && i < size; i++)
    {
        house_t *house = deque_take_front(deque);
        passed = house != NULL && house_get_year(house) == expected[i];
        house_destroy(house);
    }

    deque_destroy(deque);
    return passed;
}

static bool test_quick_sort(void)
{
    unsigned short years[] = {2005, 1990, 2020, 1980, 2010, 1990};
    unsigned short asc[] = {1980, 1990, 1990, 2005, 2010, 2020};
    unsigned short desc[] = {2020, 2010, 2005, 1990, 1990, 1980};
    unsigned short equal[] = {2000, 2000, 2000};
    deque_t *deque = deque_create();

    if (deque == NULL)
    {
        return false;
    }

    bool passed = !quick_sort(NULL, house_compare_asc) && !quick_sort(deque, NULL);
    deque_destroy(deque);

    return passed && test_quick_order(NULL, NULL, 0, house_compare_asc) && test_quick_order(years, years, 1, house_compare_asc) && test_quick_order(years, asc, 6, house_compare_asc) && test_quick_order(years, desc, 6, house_compare_desc) && test_quick_order(asc, asc, 6, house_compare_asc) && test_quick_order(desc, asc, 6, house_compare_asc) && test_quick_order(equal, equal, 3, house_compare_asc);
}

static bool test_many_orders(void)
{
    unsigned short years[64];
    unsigned short expected[64];

    for (size_t size = 2; size <= 64; size++)
    {
        for (size_t run = 0; run < 30; run++)
        {
            for (size_t i = 0; i < size; i++)
            {
                years[i] = 1900 + rand() % 20;
                expected[i] = years[i];
            }

            for (size_t i = 1; i < size; i++)
            {
                size_t j = i;

                while (j > 0 && expected[j - 1] > expected[j])
                {
                    unsigned short temp = expected[j];
                    expected[j] = expected[j - 1];
                    expected[j - 1] = temp;
                    j--;
                }
            }

            if (!test_quick_order(years, expected, size, house_compare_asc))
            {
                return false;
            }
        }
    }

    return true;
}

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

    if (house_compare_asc(first, second) >= 0 ||
        house_compare_asc(second, first) <= 0 ||
        house_compare_asc(first, first) != 0 ||
        house_compare_desc(first, second) <= 0 ||
        house_compare_desc(second, first) >= 0 ||
        house_compare_desc(first, first) != 0)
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

    if (cocktail_sort(NULL, house_compare_asc) ||
        cocktail_sort(deque, NULL) ||
        !cocktail_sort(deque, house_compare_asc) ||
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

    if (!cocktail_sort(deque, house_compare_asc) ||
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

    if (!cocktail_sort(deque, house_compare_asc) ||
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

    if (!cocktail_sort(deque, house_compare_desc) ||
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

    if (!cocktail_sort(deque, house_compare_desc) ||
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

    if (!cocktail_sort(deque, house_compare_asc) ||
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

    if (!cocktail_sort(deque, house_compare_asc) ||
        deque_size(deque) != 2 ||
        house_get_year(deque_get_house(deque_begin(deque))) != 1990 ||
        house_get_year(deque_get_house(deque_end(deque))) != 2020)
    {
        fputs("Two elements sorting failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    deque_destroy(deque);

    if (!test_quick_sort() || !test_many_orders())
    {
        puts("Quick sort tests failed");
        return EXIT_FAILURE;
    }

    puts("All sorting tests passed");

    return EXIT_SUCCESS;
}
