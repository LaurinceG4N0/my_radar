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

    if (!radar->sim->aircraft_list->count) {
        sfRenderWindow_close(radar->window);
        return;
    }
    while (sfRenderWindow_pollEvent(radar->window, &event)) {
        if (event.type == sfEvtClosed || (event.type == sfEvtKeyPressed
                && event.key.code == sfKeyEscape))
            sfRenderWindow_close(radar->window);
        if (event.type == sfEvtKeyPressed && event.key.code == sfKeyL)
            radar->sim->show_hitbox = !radar->sim->show_hitbox;
        if (event.type == sfEvtKeyPressed && event.key.code == sfKeyS)
            radar->sim->show_sprite = !radar->sim->show_sprite;
    }
}
