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

script_row_t *create_script_row(char *line)
{
    char **line_splitted = NULL;
    script_row_t *row = NULL;

    if (!line || line[1] != ' ')
        return NULL;
    row = init_script_row();
    if (!row)
        return NULL;
    line_splitted = split_str(line, ' ');
    if (!my_strcmp(line_splitted[0], "A"))
        parse_aircraft(line_splitted, &row);
    if (!my_strcmp(line_splitted[0], "T"))
        parse_tower(line_splitted, &row);
    free_array_char(line_splitted);
    if (validate_script_row(row)) {
        destroy_script_row(row);
        return NULL;
    }
    return row;
}

void parse_aircraft(char **line, script_row_t **row)
{
    int error = 0;

    if (!line)
        return;
    (*row)->letter = 'A';
    (*row)->count = 6;
    (*row)->numbers = malloc(sizeof(int) * 6);
    for (int i = 1; line[i]; ++i) {
        if (i > 7) {
            (*row)->count = -1;
            return;
        }
        (*row)->numbers[i - 1] = my_getnbr(line[i], &error);
    }
    if (error)
        (*row)->count = -1;
}

void parse_tower(char **line, script_row_t **row)
{
    int error = 0;

    if (!line)
        return;
    (*row)->letter = 'T';
    (*row)->count = 3;
    (*row)->numbers = malloc(sizeof(int) * 3);
    for (int i = 1; line[i]; ++i) {
        if (i > 4) {
            (*row)->count = -1;
            return;
        }
        (*row)->numbers[i - 1] = my_getnbr(line[i], &error);
        //my_printf("number: %d | error: %d\n", (*row)->numbers[i - 1], error);
    }
    if (error)
        (*row)->count = -1;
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
