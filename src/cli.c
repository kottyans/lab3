#include "cli.h"

#include <string.h>
#include <stdio.h>

struct Cli
{
    bool generate;
    size_t generate_count;
    const char *input_file;
    const char *output_file;
    bool sort;
    sort_order_t sort_order;
    bool print;
};

cli_t *cli_create(void)
{
    cli_t *cli = malloc(sizeof(cli_t));

    if (cli == NULL)
    {
        return NULL;
    }

    cli->generate = false;
    cli->generate_count = 0;
    cli->input_file = NULL;
    cli->output_file = NULL;
    cli->sort = false;
    cli->sort_order = ASCENDING_ORDER;
    cli->print = false;

    return cli;
}

void cli_destroy(cli_t *cli)
{
    free(cli);
}

bool cli_should_generate(const cli_t *cli)
{
    return cli->generate;
}

size_t cli_get_generate_count(const cli_t *cli)
{
    return cli->generate_count;
}

const char *cli_get_input_file(const cli_t *cli)
{
    return cli->input_file;
}

const char *cli_get_output_file(const cli_t *cli)
{
    return cli->output_file;
}

bool cli_should_sort(const cli_t *cli)
{
    return cli->sort;
}

sort_order_t cli_get_sort_order(const cli_t *cli)
{
    return cli->sort_order;
}

bool cli_should_print(const cli_t *cli)
{
    return cli->print;
}

static bool parse_number(const char *str, size_t *number)
{
    if (str == NULL || number == NULL || str[0] == '\0')
    {
        fputs("Incorrect generation size format\n", stderr);
        return false;
    }

    size_t current = 0;

    for (size_t i = 0; str[i] != '\0'; i++)
    {
        if (str[i] < '0' || str[i] > '9')
        {
            fputs("Incorrect generation size format\n", stderr);
            return false;
        }

        char digit = str[i] - '0';

        if (current > ((size_t)-1 - digit) / 10)
        {
            fputs("Size is too big\n", stderr);
            return false;
        }

        current = current * 10 + digit;
    }
    *number = current;
    return true;
}

bool cli_parse(int argc, char *argv[], cli_t *cli)
{
    if (cli == NULL || argv == NULL || argc < 1)
    {
        return false;
    }

    bool sort_order_defined = false;

    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "--sort") == 0 || strcmp(argv[i], "-s") == 0)
        {
            if (cli->sort)
            {
                fputs("Argument repeated\n", stderr);
                return false;
            }

            cli->sort = true;
        }
        else if (strcmp(argv[i], "--print") == 0 || strcmp(argv[i], "-P") == 0)
        {
            if (cli->print)
            {
                fputs("Argument repeated\n", stderr);
                return false;
            }

            cli->print = true;
        }
        else if (strcmp(argv[i], "--type=asc") == 0)
        {
            if (sort_order_defined)
            {
                fputs("Argument repeated\n", stderr);
                return false;
            }

            cli->sort_order = ASCENDING_ORDER;

            sort_order_defined = true;
        }
        else if (strcmp(argv[i], "--type=desc") == 0)
        {
            if (sort_order_defined)
            {
                fputs("Argument repeated\n", stderr);
                return false;
            }

            cli->sort_order = DESCENDING_ORDER;

            sort_order_defined = true;
        }
        else if (strcmp(argv[i], "-t") == 0)
        {
            if (sort_order_defined)
            {
                fputs("Argument repeated\n", stderr);
                return false;
            }

            if (i + 1 >= argc)
            {
                fputs("Sort order undefined\n", stderr);
                return false;
            }

            if (strcmp(argv[i + 1], "D") == 0)
            {
                cli->sort_order = DESCENDING_ORDER;
            }
            else if (strcmp(argv[i + 1], "A") == 0)
            {
                cli->sort_order = ASCENDING_ORDER;
            }
            else
            {
                fputs("Unknown sort order\n", stderr);
                return false;
            }

            sort_order_defined = true;

            i++;
        }
        else if (strcmp(argv[i], "-i") == 0)
        {
            if (cli->input_file != NULL)
            {
                fputs("Argument repeated\n", stderr);
                return false;
            }

            if (i + 1 >= argc || argv[i + 1][0] == '\0' || argv[i + 1][0] == '-')
            {
                fputs("File name undefined\n", stderr);
                return false;
            }

            cli->input_file = argv[i + 1];

            i++;
        }
        else if (strcmp(argv[i], "-o") == 0)
        {
            if (cli->output_file != NULL)
            {
                fputs("Argument repeated\n", stderr);
                return false;
            }

            if (i + 1 >= argc || argv[i + 1][0] == '\0' || argv[i + 1][0] == '-')
            {
                fputs("File name undefined\n", stderr);
                return false;
            }

            cli->output_file = argv[i + 1];

            i++;
        }
        else if (strncmp(argv[i], "--in=", 5) == 0)
        {
            if (cli->input_file != NULL)
            {
                fputs("Argument repeated\n", stderr);
                return false;
            }

            if (argv[i][5] == '\0')
            {
                fputs("File name undefined\n", stderr);
                return false;
            }

            cli->input_file = argv[i] + 5;
        }
        else if (strncmp(argv[i], "--out=", 6) == 0)
        {
            if (cli->output_file != NULL)
            {
                fputs("Argument repeated\n", stderr);
                return false;
            }

            if (argv[i][6] == '\0')
            {
                fputs("File name undefined\n", stderr);
                return false;
            }

            cli->output_file = argv[i] + 6;
        }
        else if (strcmp(argv[i], "-g") == 0 || strcmp(argv[i], "--generate") == 0)
        {
            if (cli->generate)
            {
                fputs("Argument repeated\n", stderr);
                return false;
            }

            if (i + 1 >= argc)
            {
                fputs("Generation size undefined\n", stderr);
                return false;
            }

            if (!parse_number(argv[i + 1], &cli->generate_count))
            {
                return false;
            }
            if (cli->generate_count == 0)
            {
                fputs("Generation size must be positive\n", stderr);
                return false;
            }

            cli->generate = true;

            i++;
        }
        else
        {
            fputs("Unknown argument\n", stderr);
            return false;
        }
    }

    if (!cli->sort && !cli->print && !cli->generate)
    {
        fputs("No mode selected\n", stderr);
        return false;
    }

    if (cli->generate && cli->input_file != NULL)
    {
        fputs("Cannot generate and read data at the same time\n", stderr);
        return false;
    }

    if (!cli->sort && sort_order_defined)
    {
        fputs("Sort order requires sortings\n", stderr);
        return false;
    }
    return true;
}