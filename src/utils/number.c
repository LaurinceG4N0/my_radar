/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Utilities for handling numbers
*/

#include <limits.h>
#include "my_radar.h"

static int my_char_isnum(char c)
{
    return ((47 < c) && (c < 58));
}

int my_getnbr(char *nb_str, int *error)
{
    int i = 0;
    int nb = 0;
    char current_char = '\0';
 
    if (nb_str == NULL || my_strlen(nb_str) == 0) {
        *error = 1;
        return (0);
    }
    while (nb_str[i]) {
        current_char = nb_str[i];
        if (!my_char_isnum(current_char)
            || nb > (INT_MAX - (current_char - '0')) / 10) {
            *error = 1;
            return (0);
        }
        nb = nb * 10 + (current_char - '0');
        i++;
    }
    return nb;
}
