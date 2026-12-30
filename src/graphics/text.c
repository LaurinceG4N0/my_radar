/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** text
*/

#include "my_radar.h"

sfText *create_text(sfFont *font, int size, sfVector2f position)
{
    sfText *text = sfText_create();

    if (!text)
        return NULL;
    sfText_setFont(text, font);
    sfText_setCharacterSize(text, size);
    sfText_setPosition(text, position);
    sfText_setFillColor(text, sfWhite);
    return text;
}
