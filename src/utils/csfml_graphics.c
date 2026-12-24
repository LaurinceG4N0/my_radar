/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Utilities for csfml graphics
*/

#include "my_radar.h"

sfRenderWindow *create_window(char *name, int win_w, int win_h)
{
    sfVideoMode mode = {win_w, win_h, 32};
    sfUint32 style = sfResize | sfClose;
    sfRenderWindow *window = NULL;

    window = sfRenderWindow_create(mode, name, style, NULL);
    return window;
}
