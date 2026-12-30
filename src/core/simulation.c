/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tools for core simulation_t
*/

#include "my_radar.h"

simulation_t *create_simulation(script_data_t **script)
{
    simulation_t *sim = malloc(sizeof(simulation_t));

    if (!sim)
        return NULL;
    sim->show_sprite = 1;
    sim->show_hitbox = 1;
    sim->landed = 0;
    sim->crashed = 0;
    sim->aircraft_list = create_aircraft_list(script);
    sim->tower_list = create_tower_list(script);
    sim->grid = malloc(sizeof(aircraft_node_t *) * GRID_SIZE);
    if (sim->grid)
        memset(sim->grid, 0, sizeof(aircraft_node_t *) * GRID_SIZE);
    if (!sim->aircraft_list || !sim->tower_list || !sim->grid) {
        destroy_simulation(sim);
        return NULL;
    }
    return sim;
}

void destroy_simulation(simulation_t *sim)
{
    if (sim->aircraft_list)
        destroy_aircraft_list(sim->aircraft_list);
    if (sim->tower_list)
        destroy_tower_list(sim->tower_list);
    free(sim);
}

void update_simulation(simulation_t *sim, float current_time)
{
    aircraft_node_t *curr = sim->aircraft_list->head;
    aircraft_node_t *next = NULL;

    for (; curr; curr = next) {
        next = curr->next;
        update_aircraft(curr->curr, current_time);
        if (curr->curr->state == ARRIVED) {
            sim->landed++;
            aircraft_list_remove(sim->aircraft_list, curr);
        }
    }
}
