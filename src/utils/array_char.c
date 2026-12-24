/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Utilities for array_char
*/

#include "my_radar.h"

void free_array_char(char **array)
{
    if (!array)
        return;
    for (int i = 0; array[i]; ++i)
        free(array[i]);
    free(array);
}
