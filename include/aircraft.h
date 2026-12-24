/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Aircraft's header
*/

#ifndef AIRCRAFT_H
    #define AIRCRAFT_H

typedef enum {
    TAKEOFF,
    FLYING,
    ARRIVED,
    DESTROYED
} aircraft_state_t

typedef struct aircraft_s {
    aircraft_state_t state;
    sfVector2f position;
    sfVector2f dest;
    sfVector2f direction;
    float speed;
    float delay;
} aircraft_t;

#endif
