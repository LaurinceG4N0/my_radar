/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** events
*/

#include "my_radar.h"

void handle_events(radar_t *radar)
{
    sfEvent event = {0};

    while (sfRenderWindow_pollEvent(radar->window, &event)) {
        if (event.type == sfEvtClosed || (event.type == sfEvtKeyPressed
                && event.key.code == sfKeyEscape))
            sfRenderWindow_close(radar->window);
    }
}
