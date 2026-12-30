/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tools for handling collisions
*/

#include "my_radar.h"

static int is_touching(aircraft_t *a, aircraft_t *b)
{
    return fabs(a->position.x - b->position.x) < HITBOX
        && fabs(a->position.y - b->position.y) < HITBOX;
}

static void check_cell(aircraft_node_t *node, aircraft_node_t *other)
{
    for (; other; other = other->cell_next) {
        if (other != node
            && is_touching(node->curr, other->curr)) {
            node->curr->state = DESTROYED;
            other->curr->state = DESTROYED;
        }
    }
}

void check_around(aircraft_node_t **grid, aircraft_node_t *node)
{
    int col = 0;
    int row = 0;

    for (int i = 0; i < 9; ++i) {
        col = node->cell % GRID_W + i % 3 - 1;
        row = node->cell / GRID_W + i / 3 - 1;
        if (col < 0 || col >= GRID_W || row < 0 || row >= GRID_H)
            continue;
        check_cell(node, grid[row * GRID_W + col]);
    }
}

static float my_distance_squared(sfVector2f *pos1, sfVector2f *pos2)
{
    float dx = pos2->x - pos1->x;
    float dy = pos2->y - pos1->y;

    return (dx * dx + dy * dy);
}

int check_safe_zone(aircraft_t *aircraft, tower_list_t *towers)
{
    float distance_squared = 0.0f;
    tower_node_t *curr = towers->head;
    sfVector2f pos;

    while (curr != NULL) {
        pos = sfSprite_getPosition(aircraft->sprite);
        distance_squared = my_distance_squared(&pos, &(curr->curr->position));
        if (distance_squared < (curr->curr->radius * curr->curr->radius))
            return (1);
        curr = curr->next;
    }
    return (0);
}
