/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Header's graphics
*/

#ifndef GRAPHICS_H
    #define GRAPHICS_H
    #include "aircraft.h"
    #include "tower.h"

typedef struct radar_s radar_t;

void draw_tower(radar_t *radar, tower_t *tower);
void draw_tower_list(radar_t *radar, tower_list_t *list);
void draw_aircraft(radar_t *radar, aircraft_t *aircraft);
void draw_aircraft_list(radar_t *radar, aircraft_list_t *list);

#endif
