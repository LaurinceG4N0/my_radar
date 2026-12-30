/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tools for manipulating aircrafts_t
*/

#include "my_radar.h"

aircraft_node_t *create_aircraft_node(aircraft_t *aircraft)
{
    aircraft_node_t *node = malloc(sizeof(aircraft_node_t));

    if (!node)
        return NULL;
    node->curr = aircraft;
    node->prev = NULL;
    node->next = NULL;
    node->cell_prev = NULL;
    node->cell_next = NULL;
    node->cell = -1;
    return node;
}

void destroy_aircraft_node(aircraft_node_t *node)
{
    destroy_aircraft(node->curr);
    free(node);
}
