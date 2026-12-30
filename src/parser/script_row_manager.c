/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tools to manage script_row_t
*/

#include "my_radar.h"

static script_row_t *init_script_row(void)
{
    script_row_t *row = malloc(sizeof(script_row_t));

    if (!row)
        return NULL;
    row->letter = '\0';
    row->numbers = NULL;
    row->count = 0;
    return row;
}

static void normalize_spaces(char *line)
{
    for (int i = 0; line[i]; ++i)
        if (line[i] == '\t' || line[i] == '\r')
            line[i] = ' ';
}

static int read_numbers(char **line, int *numbers, int expected)
{
    int error = 0;
    int count = 0;

    for (int i = 1; line[i]; ++i) {
        if (!line[i][0])
            continue;
        if (count == expected)
            return -1;
        numbers[count] = my_getnbr(line[i], &error);
        count++;
    }
    return (error || count != expected) ? -1 : count;
}

static void parse_numbers(char **line, script_row_t *row, int expected)
{
    row->numbers = malloc(sizeof(int) * expected);
    row->count = -1;
    if (row->numbers)
        row->count = read_numbers(line, row->numbers, expected);
}

static void parse_row(char **line, script_row_t **row)
{
    if (!my_strcmp(line[0], "A"))
        parse_aircraft(line, row);
    if (!my_strcmp(line[0], "T"))
        parse_tower(line, row);
}

script_row_t *create_script_row(char *line)
{
    char **line_splitted = NULL;
    script_row_t *row = NULL;

    if (!line || !line[0])
        return NULL;
    normalize_spaces(line);
    if (line[1] != ' ')
        return NULL;
    row = init_script_row();
    if (!row)
        return NULL;
    line_splitted = split_str(line, ' ');
    parse_row(line_splitted, &row);
    free_array_char(line_splitted);
    if (validate_script_row(row)) {
        destroy_script_row(row);
        return NULL;
    }
    return row;
}

void parse_aircraft(char **line, script_row_t **row)
{
    if (!line)
        return;
    (*row)->letter = 'A';
    parse_numbers(line, *row, 6);
}

void parse_tower(char **line, script_row_t **row)
{
    if (!line)
        return;
    (*row)->letter = 'T';
    parse_numbers(line, *row, 3);
}

int validate_script_row(script_row_t *row)
{
    if (row->letter != 'A' && row->letter != 'T')
        return (1);
    if (row->count == -1)
        return (1);
    return (0);
}

void destroy_script_row(script_row_t *row)
{
    if (!row)
        return;
    if (row->numbers)
        free(row->numbers);
    free(row);
}
