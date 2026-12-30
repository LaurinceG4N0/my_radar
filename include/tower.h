/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tower's header
*/

#ifndef TOWER_H
    #define TOWER_H
    #include "utils.h"
    #define TOWER_ICON 32

typedef struct tower_s {
    sfTexture *texture;
    sfSprite *sprite;
    sfVector2f position;
    sfColor color;
    sfCircleShape *circle;
    int radius;
} tower_t;

typedef struct tower_node_s {
    tower_t *curr;
    struct tower_node_s *prev;
    struct tower_node_s *next;
} tower_node_t;

typedef struct tower_list_s {
    tower_node_t *head;
    tower_node_t *tail;
    size_t count;
} tower_list_t;

typedef struct script_row_s script_row_t;
typedef struct script_data_s script_data_t;

/* TOWER_T'S FUNCTIONS */
tower_t *create_tower(script_row_t *row);
void destroy_tower(tower_t *tower);

/* TOWER_NODE_T'S FUNCTIONS */
tower_node_t *create_tower_node(tower_t *tower);
void destroy_tower_node(tower_node_t *node);

/* TOWER_LIST_T'S FUNCTIONS */
tower_list_t *create_tower_list(script_data_t **script);
void tower_list_push_back(tower_list_t *list, tower_t *tower);
void tower_list_remove(tower_list_t *list, tower_node_t *node);
void destroy_tower_list(tower_list_t *list);

#endif
