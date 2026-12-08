#include "deque.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static house_t *create_house(unsigned short year)
{
    house_t *house = house_create("Developer", "District", HOUSE_PANEL, year, true, false, 100, 10, 50.5);
    assert(house != NULL);
    return house;
}

static deque_t *create_deque(void)
{
    deque_t *deque = deque_create();
    assert(deque != NULL);
    return deque;
}

static void check_years(deque_t *deque, unsigned short years[], size_t size)
{
    assert(deque_size(deque) == size);
    for (size_t i = 0; i < size; i++)
    {
        const house_t *house = deque_get_house(deque_get(deque, i));
        assert(house != NULL);
        assert(house_get_year(house) == years[i]);
        assert(house_is_owned(house));
    }
}

static void test_empty(void)
{
    deque_t *deque = create_deque();

    assert(deque_size(deque) == 0);
    assert(deque_size(NULL) == 0);
    assert(deque_front(deque) == NULL);
    assert(deque_back(deque) == NULL);
    assert(deque_begin(deque) == NULL);
    assert(deque_end(deque) == NULL);
    assert(deque_get(deque, 0) == NULL);
    assert(deque_take_front(deque) == NULL);
    assert(deque_take_back(deque) == NULL);
    assert(!deque_pop_front(deque));
    assert(!deque_pop_back(deque));
    assert(!deque_remove(deque, 0));
    assert(deque_to_array(deque) == NULL);
    assert(deque_begin(NULL) == NULL);
    assert(deque_end(NULL) == NULL);
    assert(deque_next(NULL) == NULL);
    assert(deque_prev(NULL) == NULL);
    assert(deque_get_house(NULL) == NULL);
    assert(deque_get(NULL, 0) == NULL);
    assert(deque_to_array(NULL) == NULL);
    assert(deque_clone(NULL) == NULL);
    assert(!deque_remove(NULL, 0));
    assert(!deque_insert(deque, NULL, 0));
    deque_clear(NULL);
    deque_destroy(NULL);
    deque_clear(deque);
    deque_destroy(deque);
}

static void test_push_pop(void)
{
    deque_t *deque = create_deque();
    house_t *first = create_house(2000);
    house_t *second = create_house(2010);

    bool added = deque_push_back(deque, first);

    assert(added);
    assert(deque_size(deque) == 1);
    assert(deque_begin(deque) == deque_end(deque));
    assert(deque_next(deque_begin(deque)) == NULL);
    assert(deque_prev(deque_begin(deque)) == NULL);

    added = deque_push_front(deque, second);

    assert(added);
    assert(!deque_push_back(deque, first));
    assert(deque_size(deque) == 2);
    assert(deque_front(deque) == second);
    assert(deque_back(deque) == first);

    bool removed = deque_pop_back(deque);

    assert(removed);
    assert(deque_size(deque) == 1);
    assert(deque_back(deque) == second);

    removed = deque_pop_front(deque);

    assert(removed);
    assert(deque_size(deque) == 0);
    assert(deque_begin(deque) == NULL);
    assert(deque_end(deque) == NULL);
    deque_destroy(deque);
}

static void test_links_and_swap(void)
{
    deque_t *deque = create_deque();
    unsigned short years[] = {1990, 2000, 2010};
    for (size_t i = 0; i < 3; i++)
    {
        assert(deque_push_back(deque, create_house(years[i])));
    }

    node_t *first = deque_begin(deque);
    node_t *last = deque_end(deque);
    node_t *middle = deque_next(first);

    assert(first != NULL && middle != NULL && last != NULL);
    assert(deque_next(middle) == last);
    assert(deque_prev(last) == middle);
    assert(deque_prev(middle) == first);
    assert(deque_prev(first) == NULL);
    assert(deque_next(last) == NULL);
    assert(deque_get(deque, 0) == first);
    assert(deque_get(deque, 1) == middle);
    assert(deque_get(deque, 2) == last);
    assert(deque_get(deque, 3) == NULL);
    check_years(deque, years, 3);

    assert(!deque_swap(NULL, last));
    assert(!deque_swap(first, NULL));
    assert(deque_swap(first, first));
    bool swapped = deque_swap(first, last);

    unsigned short expected[] = {2010, 2000, 1990};
    assert(swapped);
    check_years(deque, expected, 3);
    assert(deque_get(deque, 0) == first);
    assert(deque_get(deque, 1) == middle);
    assert(deque_get(deque, 2) == last);
    deque_destroy(deque);
}

static void test_insert_remove(void)
{
    deque_t *deque = create_deque();
    assert(deque_push_back(deque, create_house(2010)));
    assert(deque_push_back(deque, create_house(2000)));
    assert(deque_push_back(deque, create_house(1990)));
    size_t indexes[] = {0, 2, 5};
    unsigned short years[] = {1980, 2020, 2025};
    for (size_t i = 0; i < 3; i++)
    {
        house_t *house = create_house(years[i]);

        bool added = deque_insert(deque, house, indexes[i]);

        assert(added);
        assert(!deque_insert(deque, house, 1));
    }
    unsigned short expected[] = {1980, 2010, 2020, 2000, 1990, 2025};
    check_years(deque, expected, 6);
    house_t *extra = create_house(2020);
    assert(!deque_insert(NULL, extra, 0));
    assert(!deque_insert(deque, extra, 7));
    house_destroy(extra);

    assert(deque_remove(deque, 0));
    assert(deque_remove(deque, 1));
    assert(deque_remove(deque, 3));

    unsigned short remaining[] = {2010, 2000, 1990};
    check_years(deque, remaining, 3);
    assert(!deque_remove(deque, 3));
    deque_clear(deque);
    assert(deque_size(deque) == 0);
    assert(deque_begin(deque) == NULL);
    assert(deque_end(deque) == NULL);
    assert(deque_insert(deque, create_house(2020), 0));
    assert(deque_remove(deque, 0));
    assert(deque_size(deque) == 0);
    assert(deque_begin(deque) == NULL);
    assert(deque_end(deque) == NULL);
    deque_destroy(deque);
}

static void test_array(void)
{
    deque_t *deque = create_deque();
    unsigned short years[] = {2010, 2000, 1990};
    for (size_t i = 0; i < 3; i++)
    {
        assert(deque_push_back(deque, create_house(years[i])));
    }

    house_t **array = deque_to_array(deque);

    assert(array != NULL);
    for (size_t i = 0; i < 3; i++)
    {
        const house_t *original = deque_get_house(deque_get(deque, i));
        assert(array[i] != NULL && array[i] != original);
        assert(house_compare_asc(array[i], original) == 0);
        assert(!house_is_owned(array[i]));
    }
    deque_clear(deque);

    deque_t *copy = deque_from_array(array, 3);

    assert(copy != NULL);
    for (size_t i = 0; i < 3; i++)
    {
        const house_t *house = deque_get_house(deque_get(copy, i));
        assert(house != NULL && house != array[i]);
        assert(house_compare_asc(house, array[i]) == 0);
        house_destroy(array[i]);
    }
    free(array);
    check_years(copy, years, 3);
    deque_destroy(copy);
    deque_destroy(deque);

    deque_t *empty = deque_from_array(NULL, 0);

    assert(empty != NULL && deque_size(empty) == 0);
    assert(deque_to_array(empty) == NULL);
    assert(deque_from_array(NULL, 1) == NULL);
    deque_destroy(empty);
    house_t *original = create_house(2020);
    house_t *wrong_array[] = {original, NULL};
    assert(deque_from_array(wrong_array, 2) == NULL);
    assert(!house_is_owned(original));
    house_destroy(original);
}

static void test_take_and_clone(void)
{
    deque_t *deque = create_deque();
    house_t *first = create_house(2000);
    house_t *second = create_house(2001);
    assert(deque_push_back(deque, first));
    assert(deque_push_back(deque, second));

    deque_t *copy = deque_clone(deque);

    assert(copy != NULL && deque_size(copy) == 2);
    assert(deque_front(copy) != first && deque_back(copy) != second);
    assert(house_compare_asc(deque_front(copy), first) == 0);
    assert(house_compare_asc(deque_back(copy), second) == 0);
    assert(deque_front(deque) == first && deque_back(deque) == second);

    house_t *taken = deque_take_front(deque);

    assert(taken == first && !house_is_owned(taken));
    assert(deque_push_back(deque, taken));

    taken = deque_take_back(deque);

    assert(taken == first && !house_is_owned(taken));
    house_destroy(taken);

    taken = deque_take_back(deque);

    assert(taken == second && !house_is_owned(taken));
    house_destroy(taken);
    assert(deque_size(deque) == 0);
    assert(deque_front(deque) == NULL && deque_back(deque) == NULL);
    unsigned short years[] = {2000, 2001};
    check_years(copy, years, 2);
    deque_destroy(deque);
    deque_destroy(copy);
}

static void test_move_and_swap_ends(void)
{
    deque_t *first = create_deque();
    deque_t *second = create_deque();
    assert(deque_push_back(first, create_house(2000)));
    assert(deque_push_back(first, create_house(2010)));
    assert(!deque_move_end(second, first, true, true));
    assert(!deque_swap_ends(first, second, true, true));

    bool moved = deque_move_end(first, second, true, false);

    assert(moved);
    assert(deque_size(first) == 1 && deque_size(second) == 1);
    assert(house_get_year(deque_front(second)) == 2000);

    bool swapped = deque_swap_ends(first, second, false, true);

    assert(swapped);
    assert(house_get_year(deque_front(first)) == 2000);
    assert(house_get_year(deque_front(second)) == 2010);

    moved = deque_move_end(second, first, false, true);

    assert(moved);
    unsigned short years[] = {2010, 2000};
    check_years(first, years, 2);
    assert(deque_size(second) == 0);

    moved = deque_move_end(first, first, true, false);

    assert(moved);
    unsigned short rotated[] = {2000, 2010};
    check_years(first, rotated, 2);
    assert(!deque_move_end(NULL, first, true, true));
    assert(!deque_move_end(first, NULL, true, true));
    assert(!deque_swap_ends(NULL, first, true, true));
    assert(!deque_swap_ends(first, NULL, true, true));
    deque_destroy(first);
    deque_destroy(second);
}

int main(void)
{
    test_empty();
    test_push_pop();
    test_links_and_swap();
    test_insert_remove();
    test_array();
    test_take_and_clone();
    test_move_and_swap_ends();
    puts("Deque tests: OK");
    return EXIT_SUCCESS;
}
