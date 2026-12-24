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
    sim->aircrafts = NULL;
    sim->towers = NULL;
    sim->aircraft_count = 0;
    sim->tower_count = 0;
    sim->running = 0;
    script = my_readfile(script_name);
    if (parse_script(sim, script) == 84) {
        free_array_char(script);
        destroy_simulation(sim);
        return NULL;
    }
    free_array_char(script);
    return sim;
}

void destroy_simulation(simulation_t *sim)
{
    free(sim);
}
