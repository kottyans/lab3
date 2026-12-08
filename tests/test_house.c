#include "house.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static house_t *create_house(void)
{
    house_t *house = house_create("PIK", "Center", HOUSE_PANEL, 2000, false, false, 40, 10, 50.0);
    assert(house != NULL);
    return house;
}

static void test_create_and_getters(void)
{
    const char *developer = "PIK";
    const char *district = "Center";

    house_t *house = house_create(developer, district, HOUSE_PANEL, 2000, false, true, 480, 10, 50.0);

    assert(house != NULL);
    assert(strcmp(house_get_developer(house), developer) == 0);
    assert(strcmp(house_get_district(house), district) == 0);
    assert(house_get_type(house) == HOUSE_PANEL);
    assert(house_get_year(house) == 2000);
    assert(!house_has_elevator(house));
    assert(house_has_chute(house));
    assert(house_get_apartments(house) == 480);
    assert(house_get_floors(house) == 10);
    assert(house_get_average_area(house) == 50.0);
    assert(!house_is_owned(house));
    house_destroy(house);
}

static void test_wrong_strings(void)
{
    char long_name[51];
    memset(long_name, 'A', 50);
    long_name[50] = '\0';

    house_t *first = house_create(NULL, "Center", HOUSE_PANEL, 2000, false, false, 40, 10, 50.0);
    house_t *second = house_create("PIK", NULL, HOUSE_PANEL, 2000, false, false, 40, 10, 50.0);
    house_t *third = house_create(long_name, "Center", HOUSE_PANEL, 2000, false, false, 40, 10, 50.0);
    house_t *fourth = house_create("PIK", long_name, HOUSE_PANEL, 2000, false, false, 40, 10, 50.0);

    assert(first == NULL);
    assert(second == NULL);
    assert(third == NULL);
    assert(fourth == NULL);
}

static void test_string_limit(void)
{
    char name[50];
    memset(name, 'A', 49);
    name[49] = '\0';

    house_t *house = house_create(name, name, HOUSE_PANEL, 2000, false, false, 40, 10, 50.0);

    assert(house != NULL);
    assert(strcmp(house_get_developer(house), name) == 0);
    assert(strcmp(house_get_district(house), name) == 0);
    house_destroy(house);
}

static void test_owned(void)
{
    house_t *house = create_house();

    bool before = house_is_owned(house);
    bool first = house_set_owned(house);
    bool after = house_is_owned(house);
    bool second = house_set_owned(house);

    assert(!before);
    assert(first);
    assert(after);
    assert(!second);
    house_destroy(house);
}

static void test_release(void)
{
    house_t *house = create_house();
    bool set = house_set_owned(house);
    assert(set);

    bool released = house_release(house);

    assert(released);
    assert(!house_is_owned(house));
    house_destroy(house);
}

static void test_release_not_owned(void)
{
    house_t *house = create_house();

    bool released = house_release(house);

    assert(!released);
    assert(!house_is_owned(house));
    house_destroy(house);
}

static void test_null(void)
{
    house_t *house = NULL;

    bool owned = house_is_owned(house);
    bool set = house_set_owned(house);
    bool released = house_release(house);
    house_t *copy = house_clone(house);
    house_destroy(house);

    assert(!owned);
    assert(!set);
    assert(!released);
    assert(copy == NULL);
}

static void test_clone(void)
{
    house_t *house = create_house();
    bool set = house_set_owned(house);
    assert(set);

    house_t *copy = house_clone(house);

    assert(copy != NULL);
    assert(copy != house);
    assert(!house_is_owned(copy));
    assert(house_compare_asc(house, copy) == 0);
    house_destroy(house);
    assert(strcmp(house_get_developer(copy), "PIK") == 0);
    assert(strcmp(house_get_district(copy), "Center") == 0);
    assert(house_get_type(copy) == HOUSE_PANEL);
    assert(house_get_year(copy) == 2000);
    assert(!house_has_elevator(copy));
    assert(!house_has_chute(copy));
    assert(house_get_apartments(copy) == 40);
    assert(house_get_floors(copy) == 10);
    assert(house_get_average_area(copy) == 50.0);
    house_destroy(copy);
}

static void test_compare_field(house_t *second)
{
    house_t *first = create_house();
    assert(second != NULL);

    int asc = house_compare_asc(first, second);
    int reverse_asc = house_compare_asc(second, first);
    int desc = house_compare_desc(first, second);
    int reverse_desc = house_compare_desc(second, first);

    assert(asc == -1);
    assert(reverse_asc == 1);
    assert(desc == 1);
    assert(reverse_desc == -1);
    house_destroy(first);
    house_destroy(second);
}

static void test_equal(void)
{
    house_t *first = create_house();
    house_t *second = create_house();
    bool set = house_set_owned(second);
    assert(set);

    int asc = house_compare_asc(first, second);
    int desc = house_compare_desc(first, second);

    assert(asc == 0);
    assert(desc == 0);
    house_destroy(first);
    house_destroy(second);
}

static void test_priority(void)
{
    house_t *first = create_house();
    house_t *second = house_create("AAA", "AAA", HOUSE_PANEL, 2001, false, false, 20, 5, 30.0);
    assert(second != NULL);

    int result = house_compare_asc(first, second);

    assert(result == -1);
    house_destroy(first);
    house_destroy(second);
}

int main(void)
{
    test_create_and_getters();
    test_wrong_strings();
    test_string_limit();
    test_owned();
    test_release();
    test_release_not_owned();
    test_null();
    test_clone();
    test_compare_field(house_create("PIK", "Center", HOUSE_PANEL, 2001, false, false, 40, 10, 50.0));
    test_compare_field(house_create("ZZZ", "Center", HOUSE_PANEL, 2000, false, false, 40, 10, 50.0));
    test_compare_field(house_create("PIK", "West", HOUSE_PANEL, 2000, false, false, 40, 10, 50.0));
    test_compare_field(house_create("PIK", "Center", HOUSE_BRICK, 2000, false, false, 40, 10, 50.0));
    test_compare_field(house_create("PIK", "Center", HOUSE_PANEL, 2000, true, false, 40, 10, 50.0));
    test_compare_field(house_create("PIK", "Center", HOUSE_PANEL, 2000, false, true, 40, 10, 50.0));
    test_compare_field(house_create("PIK", "Center", HOUSE_PANEL, 2000, false, false, 41, 10, 50.0));
    test_compare_field(house_create("PIK", "Center", HOUSE_PANEL, 2000, false, false, 40, 11, 50.0));
    test_compare_field(house_create("PIK", "Center", HOUSE_PANEL, 2000, false, false, 40, 10, 51.0));
    test_equal();
    test_priority();
    puts("House tests: OK");
    return EXIT_SUCCESS;
}
