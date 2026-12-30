/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tools for manipulating tower_list_t
*/

#include "my_radar.h"

tower_list_t *init_tower_list(void)
{
    tower_list_t *list = malloc(sizeof(tower_list_t));

    if (!list)
        return NULL;
    list->head = NULL;
    list->tail = NULL;
    list->count = 0;
    return list;
}

tower_list_t *create_tower_list(script_data_t **script)
{
    tower_t *tower = NULL;
    script_data_t *curr = *script;
    tower_list_t *list = init_tower_list();

    if (!list)
        return NULL;
    for (; curr; curr = curr->next) {
        if (curr->row->letter != 'T')
            continue;
        tower = create_tower(curr->row);
        if (!tower) {
            destroy_tower_list(list);
            return NULL;
        }
        tower_list_push_back(list, tower);
    }
    return list;
}

void tower_list_push_back(tower_list_t *list, tower_t *tower)
{
    tower_node_t *new_node = NULL;

    if (!list)
        return;
    new_node = create_tower_node(tower);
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

void tower_list_remove(tower_list_t *list, tower_node_t *node)
{
    if (node->prev)
        node->prev->next = node->next;
    else
        list->head = node->next;
    if (node->next)
        node->next->prev = node->prev;
    else
        list->tail = node->prev;
    destroy_tower_node(node);
    (list->count)--;
}

void destroy_tower_list(tower_list_t *list)
{
    tower_node_t *curr = NULL;
    tower_node_t *next = NULL;

    curr = list->head;
    while (curr) {
        next = curr->next;
        destroy_tower_node(curr);
        curr = next;
    }
    free(list);
}
