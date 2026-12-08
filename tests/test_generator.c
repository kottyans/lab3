#include "generator.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void check_house(const house_t *house)
{
    assert(house != NULL);
    const char *developer = house_get_developer(house);
    const char *district = house_get_district(house);
    house_type_t type = house_get_type(house);
    unsigned char floors = house_get_floors(house);
    unsigned short apartments = house_get_apartments(house);
    unsigned short year = house_get_year(house);
    double area = house_get_average_area(house);

    assert(strcmp(developer, "PIK") == 0 || strcmp(developer, "Samolyot") == 0 || strcmp(developer, "Donstroy") == 0 || strcmp(developer, "LSR") == 0);
    assert(strcmp(district, "Khamovniki") == 0 || strcmp(district, "Nagatinsky Zaton") == 0 || strcmp(district, "Moskvorechye-Saburovo") == 0 || strcmp(district, "Presnensky") == 0);
    assert(type == HOUSE_PANEL || type == HOUSE_BRICK || type == HOUSE_MONOLITH);
    if (type == HOUSE_PANEL)
    {
        assert(floors >= 5 && floors <= 17);
    }
    else if (type == HOUSE_BRICK)
    {
        assert(floors >= 3 && floors <= 12);
    }
    else
    {
        assert(floors >= 5 && floors <= 30);
    }
    assert(floors <= 5 || house_has_elevator(house));
    assert(year >= 1960 && year <= 2026);
    assert(apartments >= 2 * floors && apartments <= 24 * floors);
    assert(apartments % floors == 0);
    assert(area >= 20.0 && area <= 150.0);
}

static void test_generate_house(void)
{
    for (int i = 0; i < 100; i++)
    {
        house_t *house = generate_house();

        check_house(house);
        assert(!house_is_owned(house));
        house_destroy(house);
    }
}

static void test_generate_data(void)
{
    deque_t *deque = deque_create();
    assert(deque != NULL);

    bool result = generate_data(deque, 20);

    assert(result);
    assert(deque_size(deque) == 20);
    for (size_t i = 0; i < deque_size(deque); i++)
    {
        check_house(deque_get_house(deque_get(deque, i)));
    }

    result = generate_data(deque, 5);

    assert(result);
    assert(deque_size(deque) == 25);
    deque_destroy(deque);
}

static void test_empty_data(void)
{
    deque_t *deque = deque_create();
    assert(deque != NULL);

    bool result = generate_data(deque, 0);
    bool null_result = generate_data(NULL, 1);

    assert(result);
    assert(deque_size(deque) == 0);
    assert(!null_result);
    deque_destroy(deque);
}

int main(void)
{
    srand(1);
    test_generate_house();
    test_generate_data();
    test_empty_data();
    puts("Generator tests: OK");
    return EXIT_SUCCESS;
}
