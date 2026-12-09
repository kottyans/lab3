#include "sort.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

typedef bool (*sort_func_t)(deque_t *, compare_func_t);

static void test_order(sort_func_t sort, const unsigned short *years, const unsigned short *expected, size_t size, compare_func_t compare)
{
    deque_t *deque = deque_create();
    assert(deque != NULL);
    house_t *houses[64];
    bool found[64] = {false};
    assert(size <= 64);

    for (size_t i = 0; i < size; i++)
    {
        houses[i] = house_create("PIK", "Center", HOUSE_PANEL, years[i], true, false, 50, 5, 45.5);
        assert(houses[i] != NULL);
        assert(deque_push_back(deque, houses[i]));
    }

    bool sorted = sort(deque, compare);

    assert(sorted);
    assert(deque_size(deque) == size);

    for (size_t i = 0; i < size; i++)
    {
        const house_t *house = deque_get_house(deque_get(deque, i));
        assert(house != NULL);
        assert(house_get_year(house) == expected[i]);

        size_t j = 0;
        while (j < size && houses[j] != house)
        {
            j++;
        }
        assert(j < size);
        assert(!found[j]);
        found[j] = true;
    }

    deque_destroy(deque);
}

static void test_invalid(sort_func_t sort)
{
    deque_t *deque = deque_create();
    assert(deque != NULL);

    bool no_deque = sort(NULL, house_compare_asc);
    bool no_compare = sort(deque, NULL);

    assert(!no_deque);
    assert(!no_compare);
    deque_destroy(deque);
}

static void test_cases(sort_func_t sort)
{
    unsigned short years[] = {2005, 1990, 2020, 1980, 2010, 1990};
    unsigned short asc[] = {1980, 1990, 1990, 2005, 2010, 2020};
    unsigned short desc[] = {2020, 2010, 2005, 1990, 1990, 1980};
    unsigned short equal[] = {2000, 2000, 2000};
    unsigned short two[] = {2020, 1990};
    unsigned short two_asc[] = {1990, 2020};

    test_order(sort, NULL, NULL, 0, house_compare_asc);
    test_order(sort, years, years, 1, house_compare_asc);
    test_order(sort, two, two_asc, 2, house_compare_asc);
    test_order(sort, years, asc, 6, house_compare_asc);
    test_order(sort, years, desc, 6, house_compare_desc);
    test_order(sort, asc, asc, 6, house_compare_asc);
    test_order(sort, desc, asc, 6, house_compare_asc);
    test_order(sort, desc, desc, 6, house_compare_desc);
    test_order(sort, equal, equal, 3, house_compare_asc);
}

static void test_many_orders(sort_func_t sort)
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

            test_order(sort, years, expected, size, house_compare_asc);
        }
    }
}

static void test_equal_order(void)
{
    deque_t *deque = deque_create();
    assert(deque != NULL);
    house_t *houses[3];

    for (size_t i = 0; i < 3; i++)
    {
        houses[i] = house_create("PIK", "Center", HOUSE_PANEL, 2000, true, false, 50, 5, 45.5);
        assert(houses[i] != NULL);
        assert(deque_push_back(deque, houses[i]));
    }

    bool sorted = cocktail_sort(deque, house_compare_asc);

    assert(sorted);
    assert(deque_size(deque) == 3);
    for (size_t i = 0; i < 3; i++)
    {
        assert(deque_get_house(deque_get(deque, i)) == houses[i]);
    }
    deque_destroy(deque);
}

int main(void)
{
    srand(1);
    test_invalid(cocktail_sort);
    test_invalid(quick_sort);
    test_cases(cocktail_sort);
    test_cases(quick_sort);
    test_many_orders(cocktail_sort);
    test_many_orders(quick_sort);
    test_equal_order();
    puts("Sort tests: OK");
    return EXIT_SUCCESS;
}
