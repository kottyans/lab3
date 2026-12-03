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

house_t *generate_house(void)
{
    const char *developer = developers[rand() % 4];
    const char *district = districts[rand() % 4];
    const house_type_t house_type = house_types[rand() % 3];

    unsigned char floors = 0;
    if (house_type == HOUSE_PANEL)
    {
        floors = 5 + (rand() % (17 - 5 + 1));
    }
    else if (house_type == HOUSE_BRICK)
    {
        floors = 3 + (rand() % (12 - 3 + 1));
    }
    else
    {
        floors = 5 + (rand() % (30 - 5 + 1));
    }

    bool has_elevator = true;
    if (floors <= 5)
    {
        has_elevator = (rand() % 2 == 1);
    }

    unsigned short year = 1960 + (rand() % (2026 - 1960 + 1));

    bool has_chute = false;
    unsigned char chance = rand() % 100;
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

    unsigned char apartments_per_floor = 2 + (rand() % (8 - 2 + 1));

    unsigned char apartments = apartments_per_floor * floors;

    double average_area = (2000 + (rand() % 13001)) / 100.0;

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
