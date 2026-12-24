/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Utilities for string
*/

#include "my_radar.h"

int my_strlen(const char *str)
{
    int len = 0;

    for (; str[len]; ++len);
    return len;
}

int my_strcmp(const char *first, const char *second)
{
    int idx = 0;

    if (!first || !second)
        return (0);
    while (first[idx] != '\0' && second[idx] != '\0') {
        if (first[idx] != second[idx])
            return first[idx] - second[idx];
        idx++;
    }
    return (0);
}
