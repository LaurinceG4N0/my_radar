/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Utils'header
*/

#ifndef UTILS_H
    #define UTILS_H
    #include <stdarg.h>
    #include <unistd.h>

int my_printf(const char *format, ...);

int my_strlen(const char *str);
int my_strcmp(const char *first, const char *second);

int handle_arguments(int ac, char **av);

#endif
