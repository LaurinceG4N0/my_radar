/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tools for core simulation_t
*/

#include "my_radar.h"

simulation_t *create_simulation(const char *script_name)
{
    char **script = NULL;
    simulation_t *sim = malloc(sizeof(simulation_t));

    if (!sim)
        return NULL;
    sim->aircraft_list = NULL;
    sim->tower_list = NULL;
    sim->running = 0;
    script = my_readfile(script_name);
    free_array_char(script);
    return sim;
}

void destroy_simulation(simulation_t *sim)
{
    free(sim);
}
