/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tools for manipulating tower_t
*/

#include "my_radar.h"

static void tower_set_sprite(tower_t *tower)
{
    sfVector2f scale;

    scale = (sfVector2f){(tower->radius / 512.0f), (tower->radius / 512.0f)};
    sfSprite_setPosition(tower->sprite, (sfVector2f){
        tower->position.x - tower->radius / 2.0f,
        tower->position.y - tower->radius / 2.0f});
    sfSprite_setScale(tower->sprite, scale);
}

tower_t *create_tower(script_row_t *row)
{
    tower_t *tower = malloc(sizeof(tower_t));

    if (!tower)
        return NULL;
    tower->texture = load_texture("./assets/img/tower.png");
    tower->sprite = create_sprite(tower->texture);
    tower->circle = sfCircleShape_create();
    if (!tower->sprite || !tower->circle) {
        destroy_tower(tower);
        return NULL;
    }
    tower->position = (sfVector2f){(float)row->numbers[0],
        (float)row->numbers[1]};
    tower->radius = row->numbers[2];
    tower_set_sprite(tower);
    return tower;
}

void destroy_tower(tower_t *tower)
{
    if (tower == NULL)
        return;
    if (tower->texture)
        sfTexture_destroy(tower->texture);
    if (tower->sprite)
        sfSprite_destroy(tower->sprite);
    if (tower->circle)
        sfCircleShape_destroy(tower->circle);
    free(tower);
}
