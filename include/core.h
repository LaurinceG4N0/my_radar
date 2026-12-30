/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Core's header
*/

#ifndef CORE_H
    #define CORE_H
    #define CELL 40
    #define GRID_W 48
    #define GRID_H 27
    #define GRID_SIZE 1296
    #include "aircraft.h"
    #include "tower.h"

typedef struct simulation_s {
    aircraft_list_t *aircraft_list;
    tower_list_t *tower_list;
    aircraft_node_t **grid;
    int show_sprite;
    int show_hitbox;
    int landed;
    int crashed;
} simulation_t;

simulation_t *create_simulation(script_data_t **script);
void update_simulation(simulation_t *sim, float current_time);
void destroy_simulation(simulation_t *sim);

#endif
