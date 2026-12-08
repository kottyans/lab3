#include "io.h"

#include <string.h>
#include <limits.h>

bool io_write_csv(FILE *file, const deque_t *deque)
{
    if (file == NULL || deque == NULL)
    {
        return false;
    }

    if (fputs("Developer,District,Type,Year,Elevator,Chute,Apartments,Floors,Average area\n", file) == EOF)
    {
        return false;
    }

    deque_t *copy = deque_clone(deque);

    if (copy == NULL)
    {
        return false;
    }

    while (deque_size(copy) > 0)
    {
        const house_t *house = deque_front(copy);

        if (fprintf(file, "%s,%s,%d,%hu,%d,%d,%hu,%hhu,%.2f\n",
                    house_get_developer(house),
                    house_get_district(house),
                    house_get_type(house),
                    house_get_year(house),
                    house_has_elevator(house),
                    house_has_chute(house),
                    house_get_apartments(house),
                    house_get_floors(house),
                    house_get_average_area(house)) < 0)
        {
            deque_destroy(copy);
            return false;
        }

        deque_pop_front(copy);
    }

    deque_destroy(copy);
    return true;
}

bool io_read_csv(FILE *file, deque_t *deque)
{
    if (file == NULL || deque == NULL)
    {
        return false;
    }

    char line[256];

    if (fgets(line, sizeof(line), file) == NULL)
    {
        return false;
    }

    if (strcmp(line, "Developer,District,Type,Year,Elevator,Chute,Apartments,Floors,Average area\n") != 0)
    {
        return false;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (strcmp(line, "\n") == 0)
        {
            continue;
        }

        size_t length = strlen(line);

        if (length == sizeof(line) - 1 && line[length - 1] != '\n')
        {
            return false;
        }

        char developer[50];
        char district[50];
        int type;
        int year;
        int elevator;
        int chute;
        int apartments;
        int floors;
        double average_area;
        char extra;

        if (sscanf(line, "%49[^,],%49[^,],%1d,%5d,%1d,%1d,%5d,%3d,%lf %c", developer,
                   district,
                   &type,
                   &year,
                   &elevator,
                   &chute,
                   &apartments,
                   &floors,
                   &average_area,
                   &extra) != 9)
        {
            return false;
        }

        if (type < HOUSE_PANEL || type > HOUSE_MONOLITH ||
            year < 1 || year > USHRT_MAX ||
            (elevator != 0 && elevator != 1) ||
            (chute != 0 && chute != 1) ||
            apartments < 1 || apartments > USHRT_MAX ||
            floors < 1 || floors > UCHAR_MAX ||
            average_area <= 0)
        {
            return false;
        }

        house_t *house = house_create(developer, district, type, year, elevator, chute, apartments, floors, average_area);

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

    if (ferror(file) != 0)
    {
        return false;
    }

    return true;
}

static const char *house_type_to_string(house_type_t type)
{
    if (type == HOUSE_PANEL)
    {
        return "PANEL";
    }
    else if (type == HOUSE_BRICK)
    {
        return "BRICK";
    }
    else if (type == HOUSE_MONOLITH)
    {
        return "MONOLITH";
    }
    else
    {
        return "UNKNOWN";
    }
}

bool io_print_table(FILE *file, const deque_t *deque)
{
    if (file == NULL || deque == NULL)
    {
        return false;
    }

    if (fprintf(file, "%-50s %-50s %-10s %-6s %-10s %-7s %-12s %-8s %-15s\n",
                "Developer",
                "District",
                "Type",
                "Year",
                "Elevator",
                "Chute",
                "Apartments",
                "Floors",
                "Average area") < 0)
    {
        return false;
    }

    deque_t *copy = deque_clone(deque);

    if (copy == NULL)
    {
        return false;
    }

    while (deque_size(copy) > 0)
    {
        const house_t *house = deque_front(copy);

        if (fprintf(file, "%-50s %-50s %-10s %-6hu %-10s %-7s %-12hu %-8hhu %-15.2f\n",
                    house_get_developer(house),
                    house_get_district(house),
                    house_type_to_string(house_get_type(house)),
                    house_get_year(house),
                    house_has_elevator(house) ? "YES" : "NO",
                    house_has_chute(house) ? "YES" : "NO",
                    house_get_apartments(house),
                    house_get_floors(house),
                    house_get_average_area(house)) < 0)
        {
            deque_destroy(copy);
            return false;
        }

        deque_pop_front(copy);
    }

    deque_destroy(copy);
    return true;
}