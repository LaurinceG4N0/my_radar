/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tools for displaying aircraft
*/

#include "my_radar.h"

void draw_aircraft(radar_t *radar, aircraft_t *aircraft)
{
    if (radar->sim->show_sprite && aircraft->state == FLYING)
        sfRenderWindow_drawSprite(radar->window, aircraft->sprite, NULL);
}

void draw_aircraft_list(radar_t *radar, aircraft_list_t *list)
{
    aircraft_node_t *curr = list->head;

    for (; curr; curr = curr->next) {
        draw_aircraft(radar, curr->curr);
    }
}
