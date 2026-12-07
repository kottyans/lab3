#pragma once

#include <stdbool.h>

typedef enum
{
    HOUSE_PANEL,
    HOUSE_BRICK,
    HOUSE_MONOLITH
} house_type_t;

typedef struct House house_t;

house_t *house_create(
    const char *developer,
    const char *district,
    house_type_t type,
    unsigned short year,
    bool has_elevator,
    bool has_chute,
    unsigned char apartments,
    unsigned char floors,
    double average_area);

void house_destroy(house_t *house);

const char *house_get_developer(const house_t *house);
const char *house_get_district(const house_t *house);
house_type_t house_get_type(const house_t *house);
unsigned short house_get_year(const house_t *house);
bool house_has_elevator(const house_t *house);
bool house_has_chute(const house_t *house);
unsigned char house_get_apartments(const house_t *house);
unsigned char house_get_floors(const house_t *house);
double house_get_average_area(const house_t *house);

bool house_is_owned(const house_t *house);

bool house_set_owned(house_t *house);
bool house_release(house_t *house);

house_t *house_clone(const house_t *house);

/**
 * @brief Сравнивает дома по всем полям в порядке возрастания.
 * @param first Первый дом (не NULL).
 * @param second Второй дом (не NULL).
 * @return -1, 0 или 1, если первый дом меньше, равен или больше второго.
 */
int house_compare_asc(const house_t *first, const house_t *second);

/**
 * @brief Сравнивает дома в обратном порядке.
 * @param first Первый дом (не NULL).
 * @param second Второй дом (не NULL).
 * @return Результат сравнения в порядке убывания.
 */
int house_compare_desc(const house_t *first, const house_t *second);
