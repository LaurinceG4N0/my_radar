/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Core's header
*/

#ifndef CORE_H
    #define CORE_H

typedef struct aircraft_list_s aircraft_list_t;

typedef struct tower_list_s tower_list_t;

typedef struct script_data_s script_data_t;

typedef struct simulation_s {
    aircraft_list_t *aircraft_list;
    tower_list_t *tower_list;
    int show_sprite;
    int show_hitbox;
    int landed;
    int crashed;
} simulation_t;

simulation_t *create_simulation(script_data_t **script);
void update_simulation(simulation_t *sim, float current_time);
void destroy_simulation(simulation_t *sim);

#endif
