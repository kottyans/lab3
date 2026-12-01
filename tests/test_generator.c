#include "generator.h"
#include "house.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    srand((unsigned int)time(NULL));
    house_t *house = generate_house();
    if (house == NULL)
    {
        fputs("House generation failed", stderr);
        return EXIT_FAILURE;
    }
    
    printf("Developer: %s\n", house_get_developer(house));
    printf("District: %s\n", house_get_district(house));
    printf("House type: %d\n", house_get_type(house));
    printf("Year: %hu\n", house_get_year(house));
    printf("Elevator: %s\n", house_has_elevator(house) ? "YES" : "NO");
    printf("Chute: %s\n", house_has_chute(house) ? "YES" : "NO");
    printf("Apartments: %hhu\n", house_get_apartments(house));
    printf("Floors: %hhu\n", house_get_floors(house));
    printf("Average area: %.2f\n", house_get_average_area(house));

    house_destroy(house);
    return EXIT_SUCCESS;
}