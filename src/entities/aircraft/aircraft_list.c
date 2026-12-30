/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tools for manipulating aircraft_list_t
*/

#include "my_radar.h"

aircraft_list_t *init_aircraft_list(void)
{
    aircraft_list_t *list = malloc(sizeof(aircraft_list_t));

    if (!list)
        return NULL;
    list->head = NULL;
    list->tail = NULL;
    list->count = 0;
    return list;
}

aircraft_list_t *create_aircraft_list(script_data_t **script)
{
    aircraft_t *aircraft = NULL;
    aircraft_list_t *list = init_aircraft_list();
    script_data_t *curr = *script;

    if (!list)
        return NULL;
    for (; curr; curr = curr->next) {
        if (curr->row->letter != 'A')
            continue;
        aircraft = create_aircraft(curr->row);
        if (!aircraft) {
            destroy_aircraft_list(list);
            return NULL;
        }
        aircraft_list_push_back(list, aircraft);
    }
    return list;
}

void aircraft_list_push_back(aircraft_list_t *list, aircraft_t *aircraft)
{
    aircraft_node_t *new_node = NULL;

    if (!list)
        return;
    new_node = create_aircraft_node(aircraft);
    if (!new_node)
        return;
    new_node->prev = list->tail;
    if (list->tail)
        list->tail->next = new_node;
    else
        list->head = new_node;
    list->tail = new_node;
    (list->count)++;
}

void aircraft_list_remove(aircraft_list_t *list, aircraft_node_t *node)
{
    if (!list || !node)
        return;
    if (node->prev)
        node->prev->next = node->next;
    else
        list->head = node->next;
    if (node->next)
        node->next->prev = node->prev;
    else
        list->tail = node->prev;
    destroy_aircraft_node(node);
    (list->count)--;
}

void destroy_aircraft_list(aircraft_list_t *list)
{
    aircraft_node_t *curr = NULL;
    aircraft_node_t *next = NULL;

    curr = list->head;
    while (curr) {
        next = curr->next;
        destroy_aircraft_node(curr);
        curr = next;
    }
    free(list);
}
