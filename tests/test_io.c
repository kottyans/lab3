#include "io.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static const char *header = "Developer,District,Type,Year,Elevator,Chute,Apartments,Floors,Average area\n";

static deque_t *create_deque(void)
{
    deque_t *deque = deque_create();
    assert(deque != NULL);
    house_t *houses[] = {
        house_create("PIK", "Khamovniki", HOUSE_PANEL, 2005, true, false, 50, 5, 45.50),
        house_create("LSR", "Presnensky", HOUSE_BRICK, 1990, false, true, 80, 10, 60.25),
        house_create("Donstroy", "Nagatinsky Zaton", HOUSE_MONOLITH, 2020, true, true, 480, 20, 85.75)};
    for (size_t i = 0; i < 3; i++)
    {
        assert(houses[i] != NULL);
        assert(deque_push_back(deque, houses[i]));
    }
    return deque;
}

static void test_null(void)
{
    deque_t *deque = deque_create();
    FILE *file = tmpfile();
    assert(deque != NULL && file != NULL);

    assert(!io_write_csv(NULL, deque));
    assert(!io_read_csv(NULL, deque));
    assert(!io_print_table(NULL, deque));
    assert(!io_write_csv(file, NULL));
    assert(!io_read_csv(file, NULL));
    assert(!io_print_table(file, NULL));

    fclose(file);
    deque_destroy(deque);
}

static void test_write(void)
{
    deque_t *deque = create_deque();
    FILE *file = tmpfile();
    assert(file != NULL);
    const char *expected[] = {header,
                              "PIK,Khamovniki,0,2005,1,0,50,5,45.50\n",
                              "LSR,Presnensky,1,1990,0,1,80,10,60.25\n",
                              "Donstroy,Nagatinsky Zaton,2,2020,1,1,480,20,85.75\n"};
    char line[256];

    bool result = io_write_csv(file, deque);
    rewind(file);

    assert(result);
    assert(deque_size(deque) == 3);
    for (size_t i = 0; i < 4; i++)
    {
        assert(fgets(line, sizeof(line), file) != NULL);
        assert(strcmp(line, expected[i]) == 0);
    }
    assert(fgets(line, sizeof(line), file) == NULL);
    assert(!ferror(file));
    fclose(file);
    deque_destroy(deque);
}

static void test_read(void)
{
    deque_t *deque = create_deque();
    deque_t *loaded = deque_create();
    FILE *file = tmpfile();
    assert(loaded != NULL && file != NULL);
    assert(io_write_csv(file, deque));
    assert(fputs("\n", file) != EOF);
    rewind(file);

    bool result = io_read_csv(file, loaded);

    assert(result);
    assert(deque_size(loaded) == 3);
    for (size_t i = 0; i < 3; i++)
    {
        const house_t *original = deque_get_house(deque_get(deque, i));
        const house_t *copy = deque_get_house(deque_get(loaded, i));
        assert(copy != NULL && copy != original);
        assert(strcmp(house_get_developer(original), house_get_developer(copy)) == 0);
        assert(strcmp(house_get_district(original), house_get_district(copy)) == 0);
        assert(house_get_type(original) == house_get_type(copy));
        assert(house_get_year(original) == house_get_year(copy));
        assert(house_has_elevator(original) == house_has_elevator(copy));
        assert(house_has_chute(original) == house_has_chute(copy));
        assert(house_get_apartments(original) == house_get_apartments(copy));
        assert(house_get_floors(original) == house_get_floors(copy));
        assert(house_get_average_area(original) == house_get_average_area(copy));
    }
    fclose(file);
    deque_destroy(loaded);
    deque_destroy(deque);
}

static void test_wrong_data(void)
{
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
    for (size_t i = 0; i < sizeof(wrong_lines) / sizeof(wrong_lines[0]); i++)
    {
        deque_t *deque = deque_create();
        FILE *file = tmpfile();
        assert(deque != NULL && file != NULL);
        assert(fputs(header, file) != EOF);
        assert(fputs(wrong_lines[i], file) != EOF);
        rewind(file);

        bool result = io_read_csv(file, deque);

        assert(!result);
        assert(deque_size(deque) == 0);
        fclose(file);
        deque_destroy(deque);
    }
}

static void test_wrong_header(void)
{
    deque_t *deque = deque_create();
    FILE *file = tmpfile();
    assert(deque != NULL && file != NULL);
    assert(fputs("Wrong header\n", file) != EOF);
    rewind(file);

    bool result = io_read_csv(file, deque);

    assert(!result);
    assert(deque_size(deque) == 0);
    fclose(file);
    deque_destroy(deque);
}

static void test_long_line(void)
{
    deque_t *deque = deque_create();
    FILE *file = tmpfile();
    assert(deque != NULL && file != NULL);
    assert(fputs(header, file) != EOF);
    assert(fputs("PIK,Center,0,2005,1,0,50,5,45.50", file) != EOF);
    for (size_t i = 0; i < 300; i++)
    {
        assert(fputc(' ', file) != EOF);
    }
    rewind(file);

    bool result = io_read_csv(file, deque);

    assert(!result);
    assert(deque_size(deque) == 0);
    fclose(file);
    deque_destroy(deque);
}

static void test_empty(void)
{
    deque_t *deque = deque_create();
    FILE *file = tmpfile();
    assert(deque != NULL && file != NULL);

    bool empty_file = io_read_csv(file, deque);
    rewind(file);
    bool written = io_write_csv(file, deque);
    rewind(file);
    bool read = io_read_csv(file, deque);

    assert(!empty_file);
    assert(written && read);
    assert(deque_size(deque) == 0);
    fclose(file);
    deque_destroy(deque);
}

static void test_table(void)
{
    deque_t *deque = create_deque();
    FILE *file = tmpfile();
    assert(file != NULL);
    char line[256];
    const char *types[] = {"PANEL", "BRICK", "MONOLITH"};
    const char *areas[] = {"45.50", "60.25", "85.75"};

    bool result = io_print_table(file, deque);
    rewind(file);

    assert(result);
    assert(deque_size(deque) == 3);
    assert(fgets(line, sizeof(line), file) != NULL);
    assert(strlen(line) == 177);
    assert(strstr(line, "Developer") != NULL);
    for (size_t i = 0; i < 3; i++)
    {
        assert(fgets(line, sizeof(line), file) != NULL);
        assert(strlen(line) == 177);
        assert(strstr(line, types[i]) != NULL);
        assert(strstr(line, areas[i]) != NULL);
        assert(strncmp(line + 120, i == 1 ? "NO" : "YES", i == 1 ? 2 : 3) == 0);
        assert(strncmp(line + 131, i == 0 ? "NO" : "YES", i == 0 ? 2 : 3) == 0);
    }
    assert(fgets(line, sizeof(line), file) == NULL);
    assert(!ferror(file));
    fclose(file);
    deque_destroy(deque);
}

int main(void)
{
    test_null();
    test_write();
    test_read();
    test_wrong_data();
    test_wrong_header();
    test_long_line();
    test_empty();
    test_table();
    puts("IO tests: OK");
    return 0;
}
