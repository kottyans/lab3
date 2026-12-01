#include "cli.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    cli_t *cli = cli_create();

    if (cli == NULL)
    {
        fputs("CLI creation failed\n", stderr);
        return EXIT_FAILURE;
    }

    if (cli_should_generate(cli) || cli_get_generate_count(cli) != 0 || cli_get_input_file(cli) != NULL ||
        cli_get_output_file(cli) != NULL || cli_should_sort(cli) || cli_get_sort_order(cli) != ASCENDING_ORDER ||
        cli_should_print(cli))
    {
        fputs("Wrong default CLI values\n", stderr);
        cli_destroy(cli);
        return EXIT_FAILURE;
    }

    char *args1[] =
        {
            "./lab3",
            "-g", "100",
            "-s",
            "-t", "D",
            "-o", "output.csv",
            "-P",
            NULL};

    if (!cli_parse(9, args1, cli))
    {
        fputs("Short arguments test failed\n", stderr);
        cli_destroy(cli);
        return EXIT_FAILURE;
    }

    if (!cli_should_generate(cli) || cli_get_generate_count(cli) != 100 || cli_get_input_file(cli) != NULL ||
        cli_get_output_file(cli) == NULL || strcmp(cli_get_output_file(cli), "output.csv") != 0 ||
        !cli_should_sort(cli) || cli_get_sort_order(cli) != DESCENDING_ORDER || !cli_should_print(cli))
    {
        fputs("Wrong short argument values\n", stderr);
        cli_destroy(cli);
        return EXIT_FAILURE;
    }

    cli_destroy(cli);

    cli = cli_create();

    if (cli == NULL)
    {
        return EXIT_FAILURE;
    }

    char *args2[] =
        {
            "./lab3",
            "--sort",
            "--type=asc",
            "--in=data.csv",
            "--out=output.txt",
            "--print",
            NULL};

    if (!cli_parse(6, args2, cli))
    {
        fputs("Long arguments test failed\n", stderr);
        cli_destroy(cli);
        return EXIT_FAILURE;
    }

    if (cli_should_generate(cli) || cli_get_generate_count(cli) != 0 || cli_get_input_file(cli) == NULL ||
        strcmp(cli_get_input_file(cli), "data.csv") != 0 || cli_get_output_file(cli) == NULL ||
        strcmp(cli_get_output_file(cli), "output.txt") != 0 || !cli_should_sort(cli) ||
        cli_get_sort_order(cli) != ASCENDING_ORDER || !cli_should_print(cli))
    {
        fputs("Wrong long argument values\n", stderr);
        cli_destroy(cli);
        return EXIT_FAILURE;
    }

    cli_destroy(cli);

    cli = cli_create();

    if (cli == NULL)
    {
        return EXIT_FAILURE;
    }

    char *args3[] =
        {
            "./lab3",
            "--generate", "250",
            "--sort",
            "--type=desc",
            NULL};

    if (!cli_parse(5, args3, cli) || !cli_should_generate(cli) || cli_get_generate_count(cli) != 250 ||
        !cli_should_sort(cli) || cli_get_sort_order(cli) != DESCENDING_ORDER)
    {
        fputs("Generation test failed\n", stderr);
        cli_destroy(cli);
        return EXIT_FAILURE;
    }

    cli_destroy(cli);

    cli = cli_create();

    if (cli == NULL)
    {
        return EXIT_FAILURE;
    }

    char *args4[] =
        {
            "./lab3",
            "-i", "data.csv",
            "-t", "A",
            "-s",
            NULL};

    if (!cli_parse(6, args4, cli) || !cli_should_sort(cli) || cli_get_sort_order(cli) != ASCENDING_ORDER ||
        cli_get_input_file(cli) == NULL || strcmp(cli_get_input_file(cli), "data.csv") != 0)
    {
        fputs("Input file test failed\n", stderr);
        cli_destroy(cli);
        return EXIT_FAILURE;
    }

    cli_destroy(cli);

    char *wrong_args[][6] =
        {
            {"./lab3", NULL},
            {"./lab3", "--unknown", NULL},
            {"./lab3", "-g", NULL},
            {"./lab3", "-g", "0", NULL},
            {"./lab3", "-g", "-10", NULL},
            {"./lab3", "-g", "12abc", NULL},
            {"./lab3", "-g", "", NULL},
            {"./lab3", "-g", "999999999999999999999999999999", NULL},
            {"./lab3", "-s", "-i", NULL},
            {"./lab3", "-i", "--sort", NULL},
            {"./lab3", "-s", "--in=", NULL},
            {"./lab3", "-s", "-o", NULL},
            {"./lab3", "-s", "--out=", NULL},
            {"./lab3", "-s", "-t", NULL},
            {"./lab3", "-s", "-t", "X", NULL},
            {"./lab3", "-g", "100", "--in=data.csv", NULL},
            {"./lab3", "-P", "--type=desc", NULL},
            {"./lab3", "-g", "100", "--generate", "200", NULL},
            {"./lab3", "-s", "--sort", NULL},
            {"./lab3", "-P", "--print", NULL},
            {"./lab3", "-s", "-i", "data.csv", "--in=other.csv", NULL},
            {"./lab3", "-s", "-o", "data.csv", "--out=other.csv", NULL},
            {"./lab3", "-s", "-t", "A", "--type=desc", NULL}};

    size_t tests_count = sizeof(wrong_args) / sizeof(wrong_args[0]);

    for (size_t i = 0; i < tests_count; i++)
    {
        cli = cli_create();

        if (cli == NULL)
        {
            return EXIT_FAILURE;
        }

        int argc = 0;

        while (wrong_args[i][argc] != NULL)
        {
            argc++;
        }

        if (cli_parse(argc, wrong_args[i], cli))
        {
            fprintf(stderr, "Wrong arguments test %zu failed\n", i + 1);
            cli_destroy(cli);
            return EXIT_FAILURE;
        }

        cli_destroy(cli);
    }

    puts("All CLI tests passed");

    return EXIT_SUCCESS;
}