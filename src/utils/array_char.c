/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Utilities for array_char
*/

#include "my_radar.h"

int is_delimiter(char c, char delim)
{
    return (c == delim);
}

int count_needed_sub_arrays(char const *str, char delim)
{
    int indice = 0;
    int counter = 0;

    while (str[indice] != '\0') {
        if (is_delimiter(str[indice], delim)) {
            counter++;
        }
        indice++;
    }
    return counter;
}

char **allocate_array_char(int nbr_sub_arrays, int capacity_array)
{
    char **array = malloc(sizeof(char *) *(nbr_sub_arrays + 1));

    for (int i = 0; i < nbr_sub_arrays; ++i) {
        array[i] = malloc(sizeof(char) * (capacity_array + 1));
    }
    return array;
}

char **split_str(char const *str, char delim)
{
    int i_str = 0;
    int nbr_sub_arrays = count_needed_sub_arrays(str, delim) + 1;
    int current_word_index = 0;
    int char_index = 0;
    char **array = allocate_array_char(nbr_sub_arrays, my_strlen(str));

    while (str[i_str] != '\0') {
        if (is_delimiter(str[i_str], delim) == 0) {
            array[current_word_index][char_index] = str[i_str];
            char_index++;
        } else {
            array[current_word_index][char_index] = '\0';
            char_index = 0;
            current_word_index++;
        }
        i_str++;
    }
    array[current_word_index][char_index] = '\0';
    array[current_word_index + 1] = NULL;
    return array;
}

void free_array_char(char **array)
{
    if (!array)
        return;
    for (int i = 0; array[i]; ++i)
        free(array[i]);
    free(array);
}
