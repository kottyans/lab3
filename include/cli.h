#pragma once

#include <stdlib.h>
#include <stdbool.h>

typedef enum
{
    DESCENDING_ORDER,
    ASCENDING_ORDER
} sort_order_t;

typedef struct Cli cli_t;

cli_t *cli_create(void);
void cli_destroy(cli_t *cli);
bool cli_parse(int argc, char *argv[], cli_t *cli);
bool cli_should_generate(const cli_t *cli);
size_t cli_get_generate_count(const cli_t *cli);
const char *cli_get_input_file(const cli_t *cli);
const char *cli_get_output_file(const cli_t *cli);
bool cli_should_sort(const cli_t *cli);
sort_order_t cli_get_sort_order(const cli_t *cli);
bool cli_should_print(const cli_t *cli);
