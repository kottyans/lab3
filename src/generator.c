#include "generator.h"

#include <stdlib.h>

static const char *developers[] = {
    "PIK",
    "Samolyot",
    "Donstroy",
    "LSR"};

static const char *districts[] = {
    "Khamovniki",
    "Nagatinsky Zaton",
    "Moskvorechye-Saburovo",
    "Presnensky"};

static const house_type_t house_types[] = {
    HOUSE_PANEL,
    HOUSE_BRICK,
    HOUSE_MONOLITH};

static int random_range(int min, int max)
{
    return min + rand() % (max - min + 1);
}

house_t *generate_house(void)
{
    const char *developer = developers[random_range(0, 3)];
    const char *district = districts[random_range(0, 3)];
    const house_type_t house_type = house_types[random_range(0, 2)];

    unsigned char floors = 0;
    if (house_type == HOUSE_PANEL)
    {
        floors = random_range(5, 17);
    }
    else if (house_type == HOUSE_BRICK)
    {
        floors = random_range(3, 12);
    }
    else
    {
        floors = random_range(5, 30);
    }

    bool has_elevator = true;
    if (floors <= 5)
    {
        has_elevator = (random_range(0, 1) == 1);
    }

    unsigned short year = random_range(1960, 2026);

    bool has_chute = false;
    unsigned char chance = random_range(0, 99);
    if (year < 1990)
    {
        has_chute = (chance < 80);
    }
    else if (year <= 2009)
    {
        has_chute = (chance < 50);
    }
    else
    {
        has_chute = (chance < 15);
    }

    unsigned char apartments_per_floor = random_range(2, 4);

    unsigned char entrances = random_range(1, 6);
    unsigned short apartments = apartments_per_floor * floors * entrances;

    double average_area = random_range(2000, 15000) / 100.0;

    house_t *house = house_create(
        developer,
        district,
        house_type,
        year,
        has_elevator,
        has_chute,
        apartments,
        floors,
        average_area);

    if (house == NULL)
    {
        return NULL;
    }

    return house;
}

bool generate_data(deque_t *deque, size_t count)
{
    if (deque == NULL)
    {
        return false;
    }

    for (size_t i = 0; i < count; i++)
    {
        house_t *house = generate_house();

        if (house == NULL)
        {
            return false;
        }

        if (!deque_push_back(deque, house))
        {
            house_destroy(house);
            return false;
        }
    }

    return true;
}
