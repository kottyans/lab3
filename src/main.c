#include "cli.h"
#include "house.h"
#include "deque.h"
#include "generator.h"
#include "sort.h"
#include "comparator.h"
#include "io.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

static bool generate_data(deque_t *deque, size_t count)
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

static bool read_data(deque_t *deque, const cli_t *cli)
{
    if (deque == NULL || cli == NULL)
    {
        return false;
    }

    const char *input_file = cli_get_input_file(cli);

    FILE *file = stdin;

    char filename[256];

    if (input_file == NULL && cli_should_print(cli) && !cli_should_sort(cli))
    {
        if (fgets(filename, sizeof(filename), file) == NULL)
        {
            return false;
        }

        size_t length = strlen(filename);

        if (length > 0 && (filename[length - 1] == '\n'))
        {
            filename[length - 1] = '\0';
        }
        else if (length == sizeof(filename) - 1)
        {
            return false;
        }

        input_file = filename;
    }

    if (input_file != NULL)
    {
        file = fopen(input_file, "r");

        if (file == NULL)
        {
            return false;
        }
    }

    bool result = io_read_csv(file, deque);

    if (file != stdin)
    {
        if (fclose(file) != 0)
        {
            return false;
        }
    }

    return result;
}

static bool write_data(const deque_t *deque, const cli_t *cli)
{
    if (deque == NULL || cli == NULL)
    {
        return false;
    }

    const char *output_file = cli_get_output_file(cli);

    FILE *file = stdout;

    if (output_file != NULL)
    {
        file = fopen(output_file, "w");

        if (file == NULL)
        {
            return false;
        }
    }

    bool result;

    if (cli_should_print(cli))
    {
        result = io_print_table(file, deque);
    }
    else
    {
        result = io_write_csv(file, deque);
    }

    if (file != stdout)
    {
        if (fclose(file) != 0)
        {
            return false;
        }
    }

    return result;
}

int main(int argc, char *argv[])
{
    cli_t *cli = cli_create();

    if (cli == NULL)
    {
        fputs("CLI creation failed\n", stderr);
        return EXIT_FAILURE;
    }

    if (!cli_parse(argc, argv, cli))
    {
        cli_destroy(cli);
        return EXIT_FAILURE;
    }

    deque_t *deque = deque_create();

    if (deque == NULL)
    {
        fputs("Deque creation failed\n", stderr);
        cli_destroy(cli);
        return EXIT_FAILURE;
    }

    bool result;

    if (cli_should_generate(cli))
    {
        srand((unsigned int)time(NULL));
        result = generate_data(deque, cli_get_generate_count(cli));
    }
    else
    {
        result = read_data(deque, cli);
    }

    if (!result)
    {
        fputs("Data loading failed\n", stderr);
        deque_destroy(deque);
        cli_destroy(cli);
        return EXIT_FAILURE;
    }

    if (cli_should_sort(cli))
    {
        compare_func_t compare;

        if (cli_get_sort_order(cli) == ASCENDING_ORDER)
        {
            compare = compare_year_asc;
        }
        else
        {
            compare = compare_year_desc;
        }

        if (!cocktail_sort(deque, compare))
        {
            fputs("Sorting failed\n", stderr);
            deque_destroy(deque);
            cli_destroy(cli);
            return EXIT_FAILURE;
        }
    }

    if (!write_data(deque, cli))
    {
        fputs("Data output failed\n", stderr);
        deque_destroy(deque);
        cli_destroy(cli);
        return EXIT_FAILURE;
    }

    deque_destroy(deque);
    cli_destroy(cli);

    return EXIT_SUCCESS;
}