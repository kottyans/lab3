#include "house.h"

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

struct House
{
    char developer[50];
    char district[50];
    house_type_t type;
    unsigned short year;
    bool has_elevator;
    bool has_chute;
    unsigned short apartments;
    unsigned char floors;
    double average_area;
    bool is_owned;
};

house_t *house_create(
    const char *developer,
    const char *district,
    house_type_t type,
    unsigned short year,
    bool has_elevator,
    bool has_chute,
    unsigned short apartments,
    unsigned char floors,
    double average_area)
{
    if (developer == NULL || district == NULL)
    {
        return NULL;
    }

    if (strlen(developer) >= 50 || strlen(district) >= 50)
    {
        return NULL;
    }

    house_t *house = malloc(sizeof(house_t));

    if (house == NULL)
    {
        return NULL;
    }

    strcpy(house->developer, developer);
    strcpy(house->district, district);
    house->type = type;
    house->year = year;
    house->has_elevator = has_elevator;
    house->has_chute = has_chute;
    house->apartments = apartments;
    house->floors = floors;
    house->average_area = average_area;
    house->is_owned = false;

    return house;
}

void house_destroy(house_t *house)
{
    free(house);
}

const char *house_get_developer(const house_t *house)
{
    return house->developer;
}

const char *house_get_district(const house_t *house)
{
    return house->district;
}

house_type_t house_get_type(const house_t *house)
{
    return house->type;
}

unsigned short house_get_year(const house_t *house)
{
    return house->year;
}

bool house_has_elevator(const house_t *house)
{
    return house->has_elevator;
}

bool house_has_chute(const house_t *house)
{
    return house->has_chute;
}

unsigned short house_get_apartments(const house_t *house)
{
    return house->apartments;
}

unsigned char house_get_floors(const house_t *house)
{
    return house->floors;
}

double house_get_average_area(const house_t *house)
{
    return house->average_area;
}

bool house_is_owned(const house_t *house)
{
    if (house == NULL)
    {
        return false;
    }

    return house->is_owned;
}

bool house_set_owned(house_t *house)
{
    if (house == NULL)
    {
        return false;
    }

    if (house->is_owned == true)
    {
        return false;
    }

    house->is_owned = true;
    return true;
}

bool house_release(house_t *house)
{
    if (house == NULL || !house->is_owned)
    {
        return false;
    }

    house->is_owned = false;
    return true;
}

house_t *house_clone(const house_t *house)
{
    if (house == NULL)
    {
        return NULL;
    }

    return house_create(
        house->developer,
        house->district,
        house->type,
        house->year,
        house->has_elevator,
        house->has_chute,
        house->apartments,
        house->floors,
        house->average_area);
}

int house_compare_asc(const house_t *first, const house_t *second)
{
    if (first->year < second->year)
    {
        return -1;
    }
    if (first->year > second->year)
    {
        return 1;
    }

    int developer_result = strcmp(first->developer, second->developer);
    if (developer_result != 0)
    {
        return developer_result < 0 ? -1 : 1;
    }

    int district_result = strcmp(first->district, second->district);
    if (district_result != 0)
    {
        return district_result < 0 ? -1 : 1;
    }

    if (first->type < second->type)
    {
        return -1;
    }
    if (first->type > second->type)
    {
        return 1;
    }

    if (first->has_elevator < second->has_elevator)
    {
        return -1;
    }
    if (first->has_elevator > second->has_elevator)
    {
        return 1;
    }

    if (first->has_chute < second->has_chute)
    {
        return -1;
    }
    if (first->has_chute > second->has_chute)
    {
        return 1;
    }

    if (first->apartments < second->apartments)
    {
        return -1;
    }
    if (first->apartments > second->apartments)
    {
        return 1;
    }

    if (first->floors < second->floors)
    {
        return -1;
    }
    if (first->floors > second->floors)
    {
        return 1;
    }

    if (first->average_area < second->average_area)
    {
        return -1;
    }
    if (first->average_area > second->average_area)
    {
        return 1;
    }

    return 0;
}

int house_compare_desc(const house_t *first, const house_t *second)
{
    return house_compare_asc(second, first);
}
