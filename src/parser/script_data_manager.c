/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tools for manipulating script_data_t
*/

#include "my_radar.h"

script_data_t *create_script_data(char *line)
{
    script_data_t *data = NULL;

    if (!line)
        return NULL;
    data = malloc(sizeof(script_data_t));
    if (!data)
        return NULL;
    data->row = create_script_row(line);
    if (!data->row) {
        destroy_script_data(data);
        return NULL;
    }
    data->next = NULL;
    return data;
}

int add_script_data(script_data_t **datas, char *line)
{
    script_data_t *new_data = NULL;

    if (!datas)
        return (1);
    new_data = create_script_data(line);
    if (!new_data)
        return (1);
    new_data->next = *datas;
    *datas = new_data;
    return (0);
}

void destroy_script_data(script_data_t *data)
{
    if (!data)
        return;
    destroy_script_row(data->row);
    free(data);
}
