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
    #define FPS 32
    #include <stdio.h>
    #include <stdarg.h>
    #include <stdlib.h>
    #include <unistd.h>
    #include <math.h>
    #include <string.h>
    #include <SFML/Graphics.h>
    #include <SFML/Window.h>
    #include <SFML/System.h>

int my_printf(const char *format, ...);

int my_strlen(const char *str);
char *my_strdup(const char *str);
int my_strcmp(const char *first, const char *second);

int my_getnbr(char *nb_str, int *error);

char **split_str(char const *str, char delim);
void free_array_char(char **array);

int display_message(int ac, char **av, int code);
int display_error(int ac, char **av, int code);

sfRenderWindow *create_window(char *name, int win_w, int win_h);
sfTexture *load_texture(char *pathname);
sfSprite *create_sprite(sfTexture *texture);

#endif
