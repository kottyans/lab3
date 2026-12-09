#include "generator.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AI_FILE "ollama_output.csv"
#define CSV "Developer,District,Type,Year,Elevator,Chute,Apartments,Floors,Average area\nPIK,Arbat,0,2000,1,0,40,10,50.25\n"

static const char *answer;
static int status;

static int run_command(const char *command)
{
    assert(strstr(command, "ollama run") != NULL);
    if (status != 0 || answer == NULL)
    {
        return status;
    }

    FILE *file = fopen(AI_FILE, "w");
    assert(file != NULL);
    fputs(answer, file);
    fclose(file);
    return 0;
}

static void test_invalid(void)
{
    deque_t *deque = deque_create();
    assert(deque != NULL);

    bool null_deque = generate_ai_data(NULL, 1);
    bool zero = generate_ai_data(deque, 0);
    bool null_run = generate_ai_data_with_runner(deque, 1, NULL);

    assert(!null_deque && zero && !null_run);
    assert(deque_size(deque) == 0);
    deque_destroy(deque);
}

static void test_success(void)
{
    deque_t *deque = deque_create();
    assert(deque != NULL);
    answer = CSV;
    status = 0;

    bool result = generate_ai_data_with_runner(deque, 1, run_command);

    assert(result);
    assert(deque_size(deque) == 1);
    assert(house_get_year(deque_front(deque)) == 2000);
    assert(strcmp(house_get_developer(deque_front(deque)), "PIK") == 0);
    deque_destroy(deque);
}

static void test_error(const char *text, int code, size_t count)
{
    deque_t *deque = deque_create();
    assert(deque != NULL);
    answer = text;
    status = code;

    bool result = generate_ai_data_with_runner(deque, count, run_command);

    assert(!result);
    assert(deque_size(deque) == 0);
    deque_destroy(deque);
}

int main(void)
{
    FILE *file = fopen(AI_FILE, "r");
    if (file != NULL)
    {
        fclose(file);
        puts("Move ollama_output.csv before running tests");
        return EXIT_FAILURE;
    }

    test_invalid();
    test_success();
    test_error(NULL, 1, 1);
    test_error(NULL, 0, 1);
    test_error("Wrong CSV\n", 0, 1);
    test_error(CSV, 0, 2);
    puts("Ollama tests: OK");
    return EXIT_SUCCESS;
}
