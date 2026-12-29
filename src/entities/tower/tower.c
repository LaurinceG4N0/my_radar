/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tools for manipulating tower_t
*/

#include "my_radar.h"

void destroy_tower(tower_t *tower)
{
    free(tower);
}
