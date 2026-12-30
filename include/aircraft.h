/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Aircraft's header
*/

#ifndef AIRCRAFT_H
    #define AIRCRAFT_H
    #include "utils.h"
    #define PLANE_W 20
    #define PLANE_H 19
    #define HITBOX 20

typedef enum {
    TAKEOFF,
    FLYING,
    ARRIVED,
    DESTROYED
} aircraft_state_t;

typedef struct aircraft_s {
    aircraft_state_t state;
    sfTexture *texture;
    sfSprite *sprite;
    sfVector2f position;
    sfVector2f arrival;
    sfVector2f direction;
    sfVector2f offset;
    sfRectangleShape *rect;
    float speed;
    float delay;
    float delta_time;
} aircraft_t;

typedef struct aircraft_node_s {
    aircraft_t *curr;
    struct aircraft_node_s *prev;
    struct aircraft_node_s *next;
    struct aircraft_node_s *cell_prev;
    struct aircraft_node_s *cell_next;
    int cell;
} aircraft_node_t;

typedef struct aircraft_list_s {
    aircraft_node_t *head;
    aircraft_node_t *tail;
    size_t count;
} aircraft_list_t;

typedef struct script_row_s script_row_t;

typedef struct script_data_s script_data_t;

/* AIRCRAFT_T'S FUNCTIONS */
aircraft_t *create_aircraft(script_row_t *infos);
void aircraft_set_direction(aircraft_t **aircraft);
void aircraft_place_sprite(aircraft_t *aircraft);
void update_aircraft(aircraft_t *aircraft, float current_time);
void destroy_aircraft(aircraft_t *aircraft);

/* AIRCRAFT_NODE_T'S FUNCTIONS */
aircraft_node_t *create_aircraft_node(aircraft_t *aircraft);
void destroy_aircraft_node(aircraft_node_t *node);

/* AIRCRAFT_LIST_T'S FUNCTIONS */
aircraft_list_t *create_aircraft_list(script_data_t **script);
void aircraft_list_push_back(aircraft_list_t *list, aircraft_t *aircraft);
void aircraft_list_remove(aircraft_list_t *list, aircraft_node_t *node);
void destroy_aircraft_list(aircraft_list_t *list);

#endif
