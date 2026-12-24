/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Core's header
*/

#ifndef CORE_H
    #define CORE_H

typedef struct aircraft_s aircraft_t;

typedef struct tower_s tower_t;

typedef struct simulation_s {
    aircraft_t **aircrafts;
    tower_t **towers;
    int aircraft_count;
    int tower_count;
    int running;
} simulation_t;

simulation_t *create_simulation(const char *script_name);
void destroy_simulation(simulation_t *sim);

#endif
