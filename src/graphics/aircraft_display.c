/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tools for displaying aircraft
*/

#include "my_radar.h"

void draw_aircraft(radar_t *radar, aircraft_t *aircraft)
{
    if (aircraft->state == DESTROYED)
        draw_explosion(radar, aircraft);
    if (aircraft->state != FLYING)
        return;
    if (radar->sim->show_hitbox) {
        sfRectangleShape_setPosition(aircraft->rect, (sfVector2f){
            aircraft->position.x - HITBOX / 2.0f,
            aircraft->position.y - HITBOX / 2.0f});
        sfRenderWindow_drawRectangleShape(radar->window, aircraft->rect, NULL);
    }
    if (radar->sim->show_sprite)
        sfRenderWindow_drawSprite(radar->window, aircraft->sprite, NULL);
}

void draw_aircraft_list(radar_t *radar, aircraft_list_t *list)
{
    aircraft_node_t *curr = list->head;

    for (; curr; curr = curr->next) {
        draw_aircraft(radar, curr->curr);
    }
}
