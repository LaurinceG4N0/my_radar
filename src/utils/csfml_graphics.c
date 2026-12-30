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
    sfUint32 style = sfFullscreen | sfClose;
    sfRenderWindow *window = NULL;

    window = sfRenderWindow_create(mode, name, style, NULL);
    return window;
}

sfTexture *load_texture(char *pathname)
{
    return sfTexture_createFromFile(pathname, NULL);
}

sfSprite *create_sprite(sfTexture *texture)
{
    sfSprite *sprite = NULL;

    if (texture == NULL)
        return NULL;
    sprite = sfSprite_create();
    sfSprite_setTexture(sprite, texture, sfTrue);
    return sprite;
}
