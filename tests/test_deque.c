#include "deque.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool test_take_and_clone(void)
{
    deque_t *deque = deque_create();
    deque_t *copy = NULL;
    house_t *first = house_create("A", "A", HOUSE_PANEL, 2000, true, false, 40, 10, 50.0);
    house_t *second = house_create("B", "B", HOUSE_BRICK, 2001, true, false, 40, 10, 50.0);
    bool passed = deque != NULL && first != NULL && second != NULL;

    if (passed)
    {
        passed = deque_front(deque) == NULL && deque_back(deque) == NULL && deque_take_front(deque) == NULL && deque_take_back(deque) == NULL;
        passed = deque_push_back(deque, first) && passed;
        passed = deque_push_back(deque, second) && passed;
        copy = deque_clone(deque);
        passed = copy != NULL && deque_size(copy) == 2 && deque_front(copy) != first && deque_back(copy) != second && passed;
        if (copy != NULL && deque_size(copy) == 2)
        {
            passed = house_compare_asc(deque_front(copy), first) == 0 && house_compare_asc(deque_back(copy), second) == 0 && passed;
        }
        passed = deque_front(deque) == first && deque_back(deque) == second && passed;
        house_t *taken = deque_take_front(deque);
        passed = taken == first && !house_is_owned(taken) && passed;
        if (taken != NULL)
        {
            passed = deque_push_back(deque, taken) && passed;
        }
        taken = deque_take_back(deque);
        passed = taken == first && !house_is_owned(taken) && passed;
        taken = deque_take_back(deque);
        passed = taken == second && !house_is_owned(taken) && deque_size(deque) == 0 && deque_front(deque) == NULL && deque_back(deque) == NULL && passed;
        passed = deque_size(copy) == 2 && passed;
    }

    if (!house_is_owned(first))
    {
        house_destroy(first);
    }
    if (!house_is_owned(second))
    {
        house_destroy(second);
    }
    deque_destroy(deque);
    deque_destroy(copy);
    return passed;
}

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
        house_destroy(house2);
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

    if (deque_begin(deque) != NULL ||
        deque_end(deque) != NULL ||
        deque_get(deque, 0) != NULL ||
        deque_begin(NULL) != NULL ||
        deque_end(NULL) != NULL ||
        deque_next(NULL) != NULL ||
        deque_prev(NULL) != NULL ||
        deque_get_house(NULL) != NULL ||
        deque_get(NULL, 0) != NULL ||
        deque_to_array(NULL) != NULL ||
        house_clone(NULL) != NULL ||
        deque_remove(deque, 0) ||
        deque_remove(NULL, 0) ||
        deque_insert(deque, NULL, 0))
    {
        fputs("Empty deque or NULL test failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    deque_clear(NULL);
    deque_destroy(NULL);
    deque_clear(deque);

    unsigned short years[] = {1990, 2000, 2010};

    for (size_t i = 0; i < 3; i++)
    {
        house_t *house = house_create(
            "Developer",
            "District",
            HOUSE_PANEL,
            years[i],
            true,
            false,
            100,
            10,
            50.5);

        if (house == NULL || !deque_push_back(deque, house))
        {
            fputs("House adding failed\n", stderr);
            house_destroy(house);
            deque_destroy(deque);
            return EXIT_FAILURE;
        }

        if (i == 0 &&
            (deque_begin(deque) != deque_end(deque) ||
             deque_next(deque_begin(deque)) != NULL ||
             deque_prev(deque_begin(deque)) != NULL ||
             deque_size(deque) != 1))
        {
            fputs("Single element test failed\n", stderr);
            deque_destroy(deque);
            return EXIT_FAILURE;
        }
    }

    node_t *first = deque_begin(deque);
    node_t *last = deque_end(deque);
    node_t *middle = deque_next(first);

    if (first == NULL ||
        last == NULL ||
        middle == NULL ||
        deque_next(middle) != last ||
        deque_prev(last) != middle ||
        deque_prev(middle) != first ||
        deque_prev(first) != NULL ||
        deque_next(last) != NULL)
    {
        fputs("Node links test failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    node_t *nodes[] = {first, middle, last};

    for (size_t i = 0; i < 3; i++)
    {
        node_t *node = deque_get(deque, i);
        const house_t *house = deque_get_house(node);

        if (node != nodes[i] ||
            house == NULL ||
            house_get_year(house) != years[i] ||
            !house_is_owned(house))
        {
            fputs("Get by index test failed\n", stderr);
            deque_destroy(deque);
            return EXIT_FAILURE;
        }
    }

    if (deque_get(deque, 3) != NULL)
    {
        fputs("Wrong index test failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    if (deque_swap(NULL, last) ||
        deque_swap(first, NULL) ||
        !deque_swap(first, first) ||
        !deque_swap(first, last))
    {
        fputs("Swap test failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    unsigned short swapped_years[] = {2010, 2000, 1990};

    for (size_t i = 0; i < 3; i++)
    {
        node_t *node = deque_get(deque, i);
        const house_t *house = deque_get_house(node);

        if (node != nodes[i] ||
            house == NULL ||
            house_get_year(house) != swapped_years[i])
        {
            fputs("Swap result test failed\n", stderr);
            deque_destroy(deque);
            return EXIT_FAILURE;
        }
    }

    if (deque_size(deque) != 3)
    {
        fputs("Swap size test failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    size_t indexes[] = {0, 2, 5};
    unsigned short insert_years[] = {1980, 2020, 2025};

    for (size_t i = 0; i < 3; i++)
    {
        house_t *house = house_create(
            "Developer",
            "District",
            HOUSE_BRICK,
            insert_years[i],
            true,
            false,
            80,
            8,
            60.5);

        if (house == NULL || !deque_insert(deque, house, indexes[i]))
        {
            fputs("Insert test failed\n", stderr);
            house_destroy(house);
            deque_destroy(deque);
            return EXIT_FAILURE;
        }

        if (deque_insert(deque, house, 1))
        {
            fputs("Repeated insert test failed\n", stderr);
            return EXIT_FAILURE;
        }
    }

    unsigned short expected_years[] = {1980, 2010, 2020, 2000, 1990, 2025};

    if (deque_size(deque) != 6)
    {
        fputs("Insert size test failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < 6; i++)
    {
        const house_t *house = deque_get_house(deque_get(deque, i));

        if (house == NULL ||
            house_get_year(house) != expected_years[i])
        {
            fputs("Insert order test failed\n", stderr);
            deque_destroy(deque);
            return EXIT_FAILURE;
        }
    }

    house_t *extra = house_clone(
        deque_get_house(deque_begin(deque)));

    if (extra == NULL)
    {
        fputs("House clone failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    if (deque_insert(NULL, extra, 0))
    {
        fputs("NULL deque insert test failed\n", stderr);
        house_destroy(extra);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    if (deque_insert(deque, extra, 7))
    {
        fputs("Wrong insert index test failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    house_destroy(extra);

    if (!deque_remove(deque, 0) ||
        !deque_remove(deque, 1) ||
        !deque_remove(deque, 3) ||
        deque_size(deque) != 3 ||
        deque_remove(deque, 3))
    {
        fputs("Remove test failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    unsigned short remaining_years[] = {2010, 2000, 1990};

    for (size_t i = 0; i < 3; i++)
    {
        const house_t *house =
            deque_get_house(deque_get(deque, i));

        if (house == NULL || house_get_year(house) != remaining_years[i])
        {
            fputs("Remove order test failed\n", stderr);
            deque_destroy(deque);
            return EXIT_FAILURE;
        }
    }

    size_t size = deque_size(deque);
    house_t **array = deque_to_array(deque);

    if (array == NULL)
    {
        fputs("To array test failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    bool array_correct = true;

    for (size_t i = 0; i < size; i++)
    {
        const house_t *original =
            deque_get_house(deque_get(deque, i));

        if (array[i] == NULL ||
            array[i] == original ||
            house_get_year(array[i]) != remaining_years[i] ||
            house_is_owned(array[i]))
        {
            array_correct = false;
        }
    }

    if (!array_correct)
    {
        fputs("Array data test failed\n", stderr);

        for (size_t i = 0; i < size; i++)
        {
            if (array[i] != NULL && !house_is_owned(array[i]))
            {
                house_destroy(array[i]);
            }
        }

        free(array);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    deque_clear(deque);

    if (deque_size(deque) != 0 ||
        deque_begin(deque) != NULL ||
        deque_end(deque) != NULL)
    {
        fputs("Clear test failed\n", stderr);

        for (size_t i = 0; i < size; i++)
        {
            house_destroy(array[i]);
        }

        free(array);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    deque_t *new_deque = deque_from_array(array, size);

    bool copy_correct = new_deque != NULL && deque_size(new_deque) == size;

    for (size_t i = 0; i < size && copy_correct; i++)
    {
        const house_t *copy =
            deque_get_house(deque_get(new_deque, i));

        if (copy == NULL ||
            copy == array[i] ||
            house_get_year(copy) != remaining_years[i] ||
            !house_is_owned(copy))
        {
            copy_correct = false;
        }
    }

    for (size_t i = 0; i < size; i++)
    {
        if (!house_is_owned(array[i]))
        {
            house_destroy(array[i]);
        }
    }

    free(array);

    if (!copy_correct)
    {
        fputs("From array test failed\n", stderr);
        deque_destroy(new_deque);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < size; i++)
    {
        const house_t *house =
            deque_get_house(deque_get(new_deque, i));

        if (house == NULL || house_get_year(house) != remaining_years[i])
        {
            fputs("Copy data test failed\n", stderr);
            deque_destroy(new_deque);
            deque_destroy(deque);
            return EXIT_FAILURE;
        }
    }

    deque_destroy(new_deque);

    deque_t *empty_deque = deque_from_array(NULL, 0);

    if (empty_deque == NULL ||
        deque_size(empty_deque) != 0)
    {
        fputs("Empty array test failed\n", stderr);
        deque_destroy(empty_deque);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    house_t **empty_array = deque_to_array(empty_deque);

    if (empty_array != NULL)
    {
        fputs("Empty deque to array test failed\n", stderr);
        free(empty_array);
        deque_destroy(empty_deque);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    deque_destroy(empty_deque);

    deque_t *wrong_deque = deque_from_array(NULL, 1);

    if (wrong_deque != NULL)
    {
        fputs("NULL array test failed\n", stderr);
        deque_destroy(wrong_deque);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    house_t *original = house_create(
        "Developer C",
        "District C",
        HOUSE_MONOLITH,
        2020,
        true,
        false,
        150,
        15,
        75.5);

    if (original == NULL)
    {
        fputs("House creation failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    house_t *copy = house_clone(original);

    if (copy == NULL ||
        copy == original ||
        strcmp(house_get_developer(copy), house_get_developer(original)) != 0 ||
        strcmp(house_get_district(copy), house_get_district(original)) != 0 ||
        house_get_type(copy) != house_get_type(original) ||
        house_get_year(copy) != house_get_year(original) ||
        house_has_elevator(copy) != house_has_elevator(original) ||
        house_has_chute(copy) != house_has_chute(original) ||
        house_get_apartments(copy) != house_get_apartments(original) ||
        house_get_floors(copy) != house_get_floors(original) ||
        house_get_average_area(copy) != house_get_average_area(original) ||
        house_is_owned(copy))
    {
        fputs("House clone test failed\n", stderr);

        if (copy != original)
        {
            house_destroy(copy);
        }

        house_destroy(original);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    house_destroy(copy);

    house_t *wrong_array[] = {original, NULL};

    wrong_deque = deque_from_array(wrong_array, 2);

    if (wrong_deque != NULL)
    {
        fputs("NULL array element test failed\n", stderr);

        if (!house_is_owned(original))
        {
            house_destroy(original);
        }

        deque_destroy(wrong_deque);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    if (!deque_insert(deque, original, 0))
    {
        fputs("Deque reuse test failed\n", stderr);
        house_destroy(original);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    if (deque_size(deque) != 1 ||
        deque_begin(deque) != deque_end(deque) ||
        deque_get_house(deque_begin(deque)) != original ||
        !deque_remove(deque, 0) ||
        deque_size(deque) != 0 ||
        deque_begin(deque) != NULL ||
        deque_end(deque) != NULL)
    {
        fputs("Single element remove test failed\n", stderr);
        deque_destroy(deque);
        return EXIT_FAILURE;
    }

    deque_destroy(deque);

    if (!test_take_and_clone())
    {
        puts("Take and clone test failed");
        return EXIT_FAILURE;
    }

    puts("All tests passed");
    return EXIT_SUCCESS;
}