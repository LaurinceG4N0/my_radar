/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Utilities for reading file
*/

#include "my_radar.h"

static int warning_max_lines(void)
{
    my_printf("Sorry, but this program has reached");
    my_printf("the maximum number of lines.\n");
    return (-1);
}

int clean_and_store_line(char **array, char *line, int *idx)
{
    size_t len_line = 0;

    if (*idx >= MAX_LINES)
        return warning_max_lines();
    len_line = my_strlen(line);
    if (len_line > 0 && line[len_line - 1] == '\n')
        line[len_line - 1] = '\0';
    array[*idx] = my_strdup(line);
    if (array[*idx] == NULL)
        return (-1);
    (*idx)++;
    return (0);
}

int check_null(FILE *file, char **array)
{
    if (file == NULL || array == NULL) {
        if (array != NULL)
            free(array);
        return (1);
    }
    return (0);
}

char **my_readfile(const char *filename)
{
    char **array = malloc(MAX_LINES * sizeof(char *));
    FILE *file = fopen(filename, "r");
    int idx_array = 0;
    char *line = NULL;
    size_t len = 0;

    if (check_null(file, array))
        return NULL;
    while (getline(&line, &len, file) != -1) {
        if (clean_and_store_line(array, line, &idx_array) == -1)
            break;
    }
    free(line);
    array[idx_array] = NULL;
    fclose(file);
    return array;
}
