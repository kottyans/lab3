#include "house.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static house_t *create_house(void)
{
    return house_create("PIK", "Center", HOUSE_PANEL, 2000, false, false, 40, 10, 50.0);
}

static bool test_create_and_getters(void)
{
    const char *developer = "PIK";
    const char *district = "Center";

    house_t *house = house_create(developer, district, HOUSE_PANEL, 2000, false, true, 480, 10, 50.0);

    bool passed = house != NULL &&
                  strcmp(house_get_developer(house), developer) == 0 &&
                  strcmp(house_get_district(house), district) == 0 &&
                  house_get_type(house) == HOUSE_PANEL &&
                  house_get_year(house) == 2000 &&
                  !house_has_elevator(house) && house_has_chute(house) &&
                  house_get_apartments(house) == 480 &&
                  house_get_floors(house) == 10 &&
                  house_get_average_area(house) == 50.0 && !house_is_owned(house);
    house_destroy(house);
    return passed;
}

static bool test_wrong_strings(void)
{
    char long_name[51];
    memset(long_name, 'A', 50);
    long_name[50] = '\0';

    house_t *first = house_create(NULL, "Center", HOUSE_PANEL, 2000, false, false, 40, 10, 50.0);
    house_t *second = house_create("PIK", NULL, HOUSE_PANEL, 2000, false, false, 40, 10, 50.0);
    house_t *third = house_create(long_name, "Center", HOUSE_PANEL, 2000, false, false, 40, 10, 50.0);
    house_t *fourth = house_create("PIK", long_name, HOUSE_PANEL, 2000, false, false, 40, 10, 50.0);

    bool passed = first == NULL && second == NULL && third == NULL && fourth == NULL;
    house_destroy(first);
    house_destroy(second);
    house_destroy(third);
    house_destroy(fourth);
    return passed;
}

static bool test_string_limit(void)
{
    char name[50];
    memset(name, 'A', 49);
    name[49] = '\0';

    house_t *house = house_create(name, name, HOUSE_PANEL, 2000, false, false, 40, 10, 50.0);

    bool passed = house != NULL && strcmp(house_get_developer(house), name) == 0 &&
                  strcmp(house_get_district(house), name) == 0;
    house_destroy(house);
    return passed;
}

static bool test_owned(void)
{
    house_t *house = create_house();
    if (house == NULL)
    {
        return false;
    }

    bool before = house_is_owned(house);
    bool first = house_set_owned(house);
    bool after = house_is_owned(house);
    bool second = house_set_owned(house);

    bool passed = !before && first && after && !second;
    house_destroy(house);
    return passed;
}

static bool test_release(void)
{
    house_t *house = create_house();
    if (house == NULL)
    {
        return false;
    }
    bool set = house_set_owned(house);

    bool released = house_release(house);

    bool passed = set && released && !house_is_owned(house);
    house_destroy(house);
    return passed;
}

static bool test_release_not_owned(void)
{
    house_t *house = create_house();
    if (house == NULL)
    {
        return false;
    }

    bool released = house_release(house);

    bool passed = !released && !house_is_owned(house);
    house_destroy(house);
    return passed;
}

static bool test_null(void)
{
    house_t *house = NULL;

    bool owned = house_is_owned(house);
    bool set = house_set_owned(house);
    bool released = house_release(house);
    house_t *copy = house_clone(house);
    house_destroy(house);

    bool passed = !owned && !set && !released && copy == NULL;
    house_destroy(copy);
    return passed;
}

static bool test_clone(void)
{
    house_t *house = create_house();
    if (house == NULL)
    {
        return false;
    }
    house_set_owned(house);

    house_t *copy = house_clone(house);

    bool passed = copy != NULL && copy != house && !house_is_owned(copy) &&
                  house_compare_asc(house, copy) == 0;
    if (copy == house)
    {
        house_destroy(house);
        return false;
    }
    house_destroy(house);
    passed = passed && strcmp(house_get_developer(copy), "PIK") == 0 &&
             strcmp(house_get_district(copy), "Center") == 0 &&
             house_get_type(copy) == HOUSE_PANEL && house_get_year(copy) == 2000 &&
             !house_has_elevator(copy) && !house_has_chute(copy) &&
             house_get_apartments(copy) == 40 && house_get_floors(copy) == 10 &&
             house_get_average_area(copy) == 50.0;
    house_destroy(copy);
    return passed;
}

static bool test_compare_field(house_t *second)
{
    house_t *first = create_house();
    if (first == NULL || second == NULL)
    {
        house_destroy(first);
        house_destroy(second);
        return false;
    }

    int asc = house_compare_asc(first, second);
    int reverse_asc = house_compare_asc(second, first);
    int desc = house_compare_desc(first, second);
    int reverse_desc = house_compare_desc(second, first);

    bool passed = asc == -1 && reverse_asc == 1 && desc == 1 && reverse_desc == -1;
    house_destroy(first);
    house_destroy(second);
    return passed;
}

static bool test_equal(void)
{
    house_t *first = create_house();
    house_t *second = create_house();
    if (first == NULL || second == NULL)
    {
        house_destroy(first);
        house_destroy(second);
        return false;
    }
    house_set_owned(second);

    int asc = house_compare_asc(first, second);
    int desc = house_compare_desc(first, second);

    bool passed = asc == 0 && desc == 0;
    house_destroy(first);
    house_destroy(second);
    return passed;
}

static bool test_priority(void)
{
    house_t *first = create_house();
    house_t *second = house_create("AAA", "AAA", HOUSE_PANEL, 2001, false, false, 20, 5, 30.0);
    if (first == NULL || second == NULL)
    {
        house_destroy(first);
        house_destroy(second);
        return false;
    }

    int result = house_compare_asc(first, second);

    bool passed = result == -1;
    house_destroy(first);
    house_destroy(second);
    return passed;
}

static bool print_result(const char *name, bool passed)
{
    printf("%s: %s\n", name, passed ? "OK" : "FAIL");
    return passed;
}

int main(void)
{
    bool passed = true;
    passed = print_result("Create and getters", test_create_and_getters()) && passed;
    passed = print_result("Wrong strings", test_wrong_strings()) && passed;
    passed = print_result("String limit", test_string_limit()) && passed;
    passed = print_result("Ownership", test_owned()) && passed;
    passed = print_result("Release", test_release()) && passed;
    passed = print_result("Release not owned", test_release_not_owned()) && passed;
    passed = print_result("NULL", test_null()) && passed;
    passed = print_result("Clone", test_clone()) && passed;
    passed = print_result("Year", test_compare_field(house_create("PIK", "Center", HOUSE_PANEL, 2001, false, false, 40, 10, 50.0))) && passed;
    passed = print_result("Developer", test_compare_field(house_create("ZZZ", "Center", HOUSE_PANEL, 2000, false, false, 40, 10, 50.0))) && passed;
    passed = print_result("District", test_compare_field(house_create("PIK", "West", HOUSE_PANEL, 2000, false, false, 40, 10, 50.0))) && passed;
    passed = print_result("Type", test_compare_field(house_create("PIK", "Center", HOUSE_BRICK, 2000, false, false, 40, 10, 50.0))) && passed;
    passed = print_result("Elevator", test_compare_field(house_create("PIK", "Center", HOUSE_PANEL, 2000, true, false, 40, 10, 50.0))) && passed;
    passed = print_result("Chute", test_compare_field(house_create("PIK", "Center", HOUSE_PANEL, 2000, false, true, 40, 10, 50.0))) && passed;
    passed = print_result("Apartments", test_compare_field(house_create("PIK", "Center", HOUSE_PANEL, 2000, false, false, 41, 10, 50.0))) && passed;
    passed = print_result("Floors", test_compare_field(house_create("PIK", "Center", HOUSE_PANEL, 2000, false, false, 40, 11, 50.0))) && passed;
    passed = print_result("Area", test_compare_field(house_create("PIK", "Center", HOUSE_PANEL, 2000, false, false, 40, 10, 51.0))) && passed;
    passed = print_result("Equal houses", test_equal()) && passed;
    passed = print_result("Year priority", test_priority()) && passed;
    return passed ? EXIT_SUCCESS : EXIT_FAILURE;
}
