#include "io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    deque_t *deque = deque_create();
    deque_t *loaded = deque_create();

    if (deque == NULL || loaded == NULL)
    {
        deque_destroy(deque);
        deque_destroy(loaded);
        return EXIT_FAILURE;
    }

    if (io_write_csv(NULL, deque) ||
        io_read_csv(NULL, deque) ||
        io_print_table(NULL, deque))
    {
        puts("NULL test failed");
        return EXIT_FAILURE;
    }

    puts("NULL test passed");

    house_t *first = house_create(
        "PIK", "Khamovniki", HOUSE_PANEL,
        2005, true, false, 50, 5, 45.50);

    house_t *second = house_create(
        "LSR", "Presnensky", HOUSE_BRICK,
        1990, false, true, 80, 10, 60.25);

    house_t *third = house_create(
        "Donstroy", "Nagatinsky Zaton", HOUSE_MONOLITH,
        2020, true, true, 480, 20, 85.75);

    house_t *houses[] = {first, second, third};

    for (size_t i = 0; i < 3; i++)
    {
        if (houses[i] == NULL ||
            !deque_push_back(deque, houses[i]))
        {
            for (size_t j = i; j < 3; j++)
            {
                house_destroy(houses[j]);
            }

            deque_destroy(deque);
            deque_destroy(loaded);
            return EXIT_FAILURE;
        }
    }

    FILE *file = fopen("test_houses.csv", "w");

    if (file == NULL)
    {
        return EXIT_FAILURE;
    }

    if (!io_write_csv(file, deque))
    {
        puts("CSV write test failed");
        fclose(file);
        return EXIT_FAILURE;
    }

    if (fclose(file) != 0)
    {
        return EXIT_FAILURE;
    }

    file = fopen("test_houses.csv", "r");

    if (file == NULL)
    {
        return EXIT_FAILURE;
    }

    char line[256];

    const char *expected_csv[] = {
        "Developer,District,Type,Year,Elevator,Chute,Apartments,Floors,Average area\n",
        "PIK,Khamovniki,0,2005,1,0,50,5,45.50\n",
        "LSR,Presnensky,1,1990,0,1,80,10,60.25\n",
        "Donstroy,Nagatinsky Zaton,2,2020,1,1,480,20,85.75\n"};

    for (size_t i = 0; i < 4; i++)
    {
        if (fgets(line, sizeof(line), file) == NULL ||
            strcmp(line, expected_csv[i]) != 0)
        {
            puts("CSV content test failed");
            fclose(file);
            return EXIT_FAILURE;
        }
    }

    if (fgets(line, sizeof(line), file) != NULL ||
        ferror(file))
    {
        puts("CSV size test failed");
        fclose(file);
        return EXIT_FAILURE;
    }

    fclose(file);

    puts("CSV write test passed");

    file = fopen("test_houses.csv", "r");

    if (file == NULL)
    {
        return EXIT_FAILURE;
    }

    if (!io_read_csv(file, loaded) ||
        deque_size(loaded) != 3)
    {
        puts("CSV read test failed");
        fclose(file);
        return EXIT_FAILURE;
    }

    fclose(file);

    for (size_t i = 0; i < 3; i++)
    {
        const house_t *original =
            deque_get_house(deque_get(deque, i));

        const house_t *copy =
            deque_get_house(deque_get(loaded, i));

        if (copy == NULL || copy == original ||
            strcmp(house_get_developer(original),
                   house_get_developer(copy)) != 0 ||
            strcmp(house_get_district(original),
                   house_get_district(copy)) != 0 ||
            house_get_type(original) != house_get_type(copy) ||
            house_get_year(original) != house_get_year(copy) ||
            house_has_elevator(original) != house_has_elevator(copy) ||
            house_has_chute(original) != house_has_chute(copy) ||
            house_get_apartments(original) != house_get_apartments(copy) ||
            house_get_floors(original) != house_get_floors(copy) ||
            house_get_average_area(original) != house_get_average_area(copy))
        {
            puts("CSV house data test failed");
            return EXIT_FAILURE;
        }
    }

    puts("CSV read test passed");

    deque_clear(loaded);

    const char *wrong_lines[] = {
        "PIK,Center,3,2005,1,0,50,5,45.50\n",
        "PIK,Center,0,0,1,0,50,5,45.50\n",
        "PIK,Center,0,99999,1,0,50,5,45.50\n",
        "PIK,Center,0,2005,2,0,50,5,45.50\n",
        "PIK,Center,0,2005,1,2,50,5,45.50\n",
        "PIK,Center,0,2005,1,0,0,5,45.50\n",
        "PIK,Center,0,2005,1,0,65536,5,45.50\n",
        "PIK,Center,0,2005,1,0,50,0,45.50\n",
        "PIK,Center,0,2005,1,0,50,256,45.50\n",
        "PIK,Center,0,2005,1,0,50,5,0\n",
        "PIK,Center,0,2005,1,0,50,5,-10.50\n",
        "PIK,Center,0,hello,1,0,50,5,45.50\n",
        "PIK,Center,0,2005,1,0,50,5\n",
        "PIK,Center,0,2005,1,0,50,5,45.50hello\n",
        "PIK,Center,0,99999999999999,1,0,50,5,45.50\n"};

    for (size_t i = 0; i < 15; i++)
    {
        file = fopen("test_wrong.csv", "w");

        if (file == NULL)
        {
            return EXIT_FAILURE;
        }

        if (fputs(expected_csv[0], file) == EOF ||
            fputs(wrong_lines[i], file) == EOF)
        {
            fclose(file);
            return EXIT_FAILURE;
        }

        if (fclose(file) != 0)
        {
            return EXIT_FAILURE;
        }

        file = fopen("test_wrong.csv", "r");

        if (file == NULL)
        {
            return EXIT_FAILURE;
        }

        if (io_read_csv(file, loaded) ||
            deque_size(loaded) != 0)
        {
            printf("Wrong CSV test %zu failed\n", i + 1);
            fclose(file);
            return EXIT_FAILURE;
        }

        fclose(file);
    }

    puts("Wrong CSV data tests passed");

    file = fopen("test_wrong.csv", "w");

    if (file == NULL)
    {
        return EXIT_FAILURE;
    }

    if (fputs("Wrong header\n", file) == EOF)
    {
        fclose(file);
        return EXIT_FAILURE;
    }

    if (fclose(file) != 0)
    {
        return EXIT_FAILURE;
    }

    file = fopen("test_wrong.csv", "r");

    if (file == NULL)
    {
        return EXIT_FAILURE;
    }

    if (io_read_csv(file, loaded))
    {
        puts("Wrong header test failed");
        fclose(file);
        return EXIT_FAILURE;
    }

    fclose(file);

    puts("Wrong header test passed");

    file = fopen("test_wrong.csv", "w");

    if (file == NULL)
    {
        return EXIT_FAILURE;
    }

    if (fputs(expected_csv[0], file) == EOF ||
        fputs("PIK,Center,0,2005,1,0,50,5,45.50", file) == EOF)
    {
        fclose(file);
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < 300; i++)
    {
        if (fputs(" ", file) == EOF)
        {
            fclose(file);
            return EXIT_FAILURE;
        }
    }

    if (fclose(file) != 0)
    {
        return EXIT_FAILURE;
    }

    file = fopen("test_wrong.csv", "r");

    if (file == NULL)
    {
        return EXIT_FAILURE;
    }

    if (io_read_csv(file, loaded) ||
        deque_size(loaded) != 0)
    {
        puts("Long line test failed");
        fclose(file);
        return EXIT_FAILURE;
    }

    fclose(file);

    puts("Long line test passed");

    file = fopen("test_empty.csv", "w");

    if (file == NULL)
    {
        return EXIT_FAILURE;
    }

    if (!io_write_csv(file, loaded))
    {
        puts("Empty CSV write test failed");
        fclose(file);
        return EXIT_FAILURE;
    }

    if (fclose(file) != 0)
    {
        return EXIT_FAILURE;
    }

    file = fopen("test_empty.csv", "r");

    if (file == NULL)
    {
        return EXIT_FAILURE;
    }

    if (!io_read_csv(file, loaded) ||
        deque_size(loaded) != 0)
    {
        puts("Empty CSV read test failed");
        fclose(file);
        return EXIT_FAILURE;
    }

    fclose(file);

    puts("Empty CSV test passed");

    file = fopen("test_table.txt", "w");

    if (file == NULL)
    {
        return EXIT_FAILURE;
    }

    if (io_write_csv(file, NULL) ||
        io_read_csv(file, NULL) ||
        io_print_table(file, NULL))
    {
        puts("NULL deque test failed");
        fclose(file);
        return EXIT_FAILURE;
    }

    if (!io_print_table(file, deque))
    {
        puts("Print table test failed");
        fclose(file);
        return EXIT_FAILURE;
    }

    if (fclose(file) != 0)
    {
        return EXIT_FAILURE;
    }

    file = fopen("test_table.txt", "r");

    if (file == NULL)
    {
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < 4; i++)
    {
        if (fgets(line, sizeof(line), file) == NULL ||
            strlen(line) != 177)
        {
            puts("Table line test failed");
            fclose(file);
            return EXIT_FAILURE;
        }
    }

    if (fgets(line, sizeof(line), file) != NULL ||
        ferror(file))
    {
        puts("Table size test failed");
        fclose(file);
        return EXIT_FAILURE;
    }

    fclose(file);

    puts("Print table test passed");

    deque_destroy(deque);
    deque_destroy(loaded);

    puts("All IO tests passed");

    return EXIT_SUCCESS;
}