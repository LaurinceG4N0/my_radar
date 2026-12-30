/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tools for displaying tower
*/

#include "my_radar.h"

static void draw_area(radar_t *radar, tower_t *tower)
{
    sfVector2f pos = {tower->position.x - tower->radius,
        tower->position.y - tower->radius};

    tower->color = (sfColor){150, 200, 235, 140};
    sfCircleShape_setPosition(tower->circle, pos);
    sfCircleShape_setRadius(tower->circle, tower->radius);
    sfCircleShape_setFillColor(tower->circle, (sfColor){150, 200, 235, 25});
    sfCircleShape_setOutlineColor(tower->circle, tower->color);
    sfCircleShape_setOutlineThickness(tower->circle, 2.0f);
    sfRenderWindow_drawCircleShape(radar->window, tower->circle, NULL);
}

void draw_tower(radar_t *radar, tower_t *tower)
{
    if (radar->sim->show_hitbox)
        draw_area(radar, tower);
    if (radar->sim->show_sprite)
        sfRenderWindow_drawSprite(radar->window, tower->sprite, NULL);
}

void draw_tower_list(radar_t *radar, tower_list_t *list)
{
    tower_node_t *curr = list->head;

    for (; curr; curr = curr->next) {
        draw_tower(radar, curr->curr);
    }
}
