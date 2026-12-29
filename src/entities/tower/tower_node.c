/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tools for manipulating tower_node_t
*/

#include "my_radar.h"

tower_node_t *create_tower_node(tower_t *tower)
{
    tower_node_t *node = malloc(sizeof(tower_node_t));

    if (!node)
        return NULL;
    node->curr = tower;
    node->prev = NULL;
    node->next = NULL;
    return node;
}

void destroy_tower_node(tower_node_t *node)
{
    destroy_tower(node->curr);
    free(node);
}
