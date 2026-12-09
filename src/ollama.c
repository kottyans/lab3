#include "generator.h"
#include "io.h"
#include <stdlib.h>

#define COMMAND_SIZE 1024
#define AI_FILE "ollama_output.csv"
#define MODEL "qwen2.5:3b"
#define PROMPT "Generate exactly %zu apartment buildings in Moscow in CSV format. Return only CSV. Header: Developer,District,Type,Year,Elevator,Chute,Apartments,Floors,Average area\nUse only real Moscow developers: PIK, Samolyot, Donstroy, LSR, MR Group, A101. Use only real Moscow districts: Khamovniki, Arbat, Sokol, Presnensky, Ramenki, Mitino, Yasenevo. Type: 0 panel, 1 brick, 2 monolith. Year: 1960-2026. Elevator and chute: 0 or 1. Floors: 3-30. Apartments: floors times 2-4 times 1-6 entrances. Area: 20-150 with two decimal places. No empty lines. No extra text."

bool generate_ai_data(deque_t *deque, size_t count)
{
    return generate_ai_data_with_runner(deque, count, system);
}

bool generate_ai_data_with_runner(deque_t *deque, size_t count, int (*run)(const char *))
{
    if (deque == NULL || run == NULL)
    {
        return false;
    }

    if (count == 0)
    {
        return true;
    }

    char command[COMMAND_SIZE];
    sprintf(command, "ollama run " MODEL " '" PROMPT "' > " AI_FILE, count);

    if (run(command) != 0)
    {
        remove(AI_FILE);
        return false;
    }

    FILE *file = fopen(AI_FILE, "r");

    if (file == NULL)
    {
        remove(AI_FILE);
        return false;
    }

    deque_t *data = deque_create();

    if (data == NULL)
    {
        fclose(file);
        remove(AI_FILE);
        return false;
    }

    bool result = io_read_csv(file, data);
    int status = fclose(file);
    remove(AI_FILE);

    if (!result || status != 0 || deque_size(data) != count)
    {
        deque_destroy(data);
        return false;
    }

    while (deque_size(data) > 0)
    {
        deque_move_end(data, deque, true, false);
    }

    deque_destroy(data);
    return true;
}
