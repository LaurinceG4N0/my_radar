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

    if (!str)
        return (0);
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
    return first[idx] - second[idx];
}

char *my_strdup(const char *str)
{
    int idx = 0;
    char *dup = NULL;

    if (!str)
        return NULL;
    dup = malloc(sizeof(char) * (my_strlen(str) + 1));
    for (; str[idx]; ++idx)
        dup[idx] = str[idx];
    dup[idx] = '\0';
    return dup;
}
