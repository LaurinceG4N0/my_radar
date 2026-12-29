/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** my_radar's header
*/

#ifndef MY_RADAR_H
    #define MY_RADAR_H
    #include "utils.h"
    #include "core.h"
    #include "parser.h"
    #include "aircraft.h"
    #include "tower.h"

typedef struct radar_s {
    sfRenderWindow *window;
    simulation_t *sim;
} radar_t;

radar_t *create_radar(const char *name);
void destroy_radar(radar_t *radar);

#endif
