#include "comparator.h"

int compare_year_asc(const house_t *first, const house_t *second)
{
    return house_get_year(first) - house_get_year(second);
}

int compare_year_desc(const house_t *first, const house_t *second)
{
    return house_get_year(second) - house_get_year(first);
}
