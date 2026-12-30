/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tools for displaying tower
*/

#include "my_radar.h"

void draw_tower(radar_t *radar, tower_t *tower)
{
    sfVector2f pos = sfSprite_getPosition(tower->sprite);

    pos.x -= tower->radius / 2;
    pos.y -= tower->radius / 2;
    tower->color = sfRed;
    sfCircleShape_setPosition(tower->circle, pos);
    sfCircleShape_setRadius(tower->circle, tower->radius);
    sfCircleShape_setFillColor(tower->circle, sfTransparent);
    sfCircleShape_setOutlineColor(tower->circle, tower->color);
    sfCircleShape_setOutlineThickness(tower->circle, 1.5f);
    sfRenderWindow_drawCircleShape(radar->window, tower->circle, NULL);
}

void draw_tower_list(radar_t *radar, tower_list_t *list)
{
    tower_node_t *curr = list->head;

    for (; curr; curr = curr->next) {
        draw_tower(radar, curr->curr);
    }
}
