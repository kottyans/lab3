#include "cli.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

static void test_default(void)
{
    cli_t *cli = cli_create();

    assert(cli != NULL);
    assert(!cli_should_generate(cli));
    assert(cli_get_generate_count(cli) == 0);
    assert(cli_get_input_file(cli) == NULL);
    assert(cli_get_output_file(cli) == NULL);
    assert(!cli_should_sort(cli));
    assert(cli_get_sort_order(cli) == ASCENDING_ORDER);
    assert(!cli_should_print(cli));
    cli_destroy(cli);
}

static void test_short_args(void)
{
    cli_t *cli = cli_create();
    assert(cli != NULL);
    char *args[] = {"./lab3", "-g", "100", "-s", "-t", "D", "-o", "output.csv", "-P", NULL};

    bool result = cli_parse(9, args, cli);

    assert(result);
    assert(cli_should_generate(cli));
    assert(cli_get_generate_count(cli) == 100);
    assert(cli_get_input_file(cli) == NULL);
    assert(cli_get_output_file(cli) != NULL);
    assert(strcmp(cli_get_output_file(cli), "output.csv") == 0);
    assert(cli_should_sort(cli));
    assert(cli_get_sort_order(cli) == DESCENDING_ORDER);
    assert(cli_should_print(cli));
    cli_destroy(cli);
}

static void test_long_args(void)
{
    cli_t *cli = cli_create();
    assert(cli != NULL);
    char *args[] = {"./lab3", "--sort", "--type=asc", "--in=data.csv", "--out=output.txt", "--print", NULL};

    bool result = cli_parse(6, args, cli);

    assert(result);
    assert(!cli_should_generate(cli));
    assert(cli_get_generate_count(cli) == 0);
    assert(cli_get_input_file(cli) != NULL);
    assert(strcmp(cli_get_input_file(cli), "data.csv") == 0);
    assert(cli_get_output_file(cli) != NULL);
    assert(strcmp(cli_get_output_file(cli), "output.txt") == 0);
    assert(cli_should_sort(cli));
    assert(cli_get_sort_order(cli) == ASCENDING_ORDER);
    assert(cli_should_print(cli));
    cli_destroy(cli);
}

static void test_generate(void)
{
    cli_t *cli = cli_create();
    assert(cli != NULL);
    char *args[] = {"./lab3", "--generate", "250", "--sort", "--type=desc", NULL};

    bool result = cli_parse(5, args, cli);

    assert(result);
    assert(cli_should_generate(cli));
    assert(cli_get_generate_count(cli) == 250);
    assert(cli_should_sort(cli));
    assert(cli_get_sort_order(cli) == DESCENDING_ORDER);
    cli_destroy(cli);
}

static void test_input(void)
{
    cli_t *cli = cli_create();
    assert(cli != NULL);
    char *args[] = {"./lab3", "-i", "data.csv", "-t", "A", "-s", NULL};

    bool result = cli_parse(6, args, cli);

    assert(result);
    assert(cli_should_sort(cli));
    assert(cli_get_sort_order(cli) == ASCENDING_ORDER);
    assert(cli_get_input_file(cli) != NULL);
    assert(strcmp(cli_get_input_file(cli), "data.csv") == 0);
    cli_destroy(cli);
}

static void test_wrong_args(void)
{
    char *wrong_args[][6] =
        {
            {"./lab3", NULL},
            {"./lab3", "-s", "--type=asc", "--type=desc", NULL},
            {"./lab3", "-s", "--type=desc", "--type=asc", NULL},
            {"./lab3", "-s", "-i", "", NULL},
            {"./lab3", "-s", "-o", "", NULL},
            {"./lab3", "-o", "-s", NULL},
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
        cli_t *cli = cli_create();
        assert(cli != NULL);
        int argc = 0;
        while (wrong_args[i][argc] != NULL)
        {
            argc++;
        }

        bool result = cli_parse(argc, wrong_args[i], cli);

        assert(!result);
        cli_destroy(cli);
    }
}

static void test_invalid_params(void)
{
    cli_t *cli = cli_create();
    assert(cli != NULL);
    char *args[] = {"./lab3", "-s", NULL};

    bool no_cli = cli_parse(2, args, NULL);
    bool no_args = cli_parse(2, NULL, cli);
    bool no_count = cli_parse(0, args, cli);

    assert(!no_cli);
    assert(!no_args);
    assert(!no_count);
    cli_destroy(cli);
    cli_destroy(NULL);
}

int main(void)
{
    test_default();
    test_short_args();
    test_long_args();
    test_generate();
    test_input();
    test_wrong_args();
    test_invalid_params();
    puts("CLI tests: OK");
    return EXIT_SUCCESS;
}
