/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Utils'header
*/

#ifndef UTILS_H
    #define UTILS_H
    #define WIN_W 1920
    #define WIN_H 1080
    #define MAX_LINES 100
    #include <stdio.h>
    #include <stdarg.h>
    #include <stdlib.h>
    #include <unistd.h>
    #include <SFML/Graphics.h>
    #include <SFML/Window.h>
    #include <SFML/System.h>

int my_printf(const char *format, ...);

char **my_readfile(const char *filename);

int my_strlen(const char *str);
char *my_strdup(const char *str);
int my_strcmp(const char *first, const char *second);

void free_array_char(char **array);

int handle_arguments(int ac, char **av);

sfRenderWindow *create_window(char *name, int win_w, int win_h);

#endif
