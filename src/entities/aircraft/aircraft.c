/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tools for manipulating aircraft_t
*/

#include "my_radar.h"

void destroy_aircraft(aircraft_t *aircraft)
{
    free(aircraft);
}
