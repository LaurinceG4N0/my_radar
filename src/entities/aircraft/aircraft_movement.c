/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** aircraft_movement
*/

#include "my_radar.h"

void aircraft_place_sprite(aircraft_t *aircraft)
{
    sfSprite_setPosition(aircraft->sprite, (sfVector2f){
        aircraft->position.x - aircraft->offset.x,
        aircraft->position.y - aircraft->offset.y});
}

static void move_aircraft(aircraft_t *aircraft, float elapsed)
{
    float d_x = aircraft->arrival.x - aircraft->position.x;
    float d_y = aircraft->arrival.y - aircraft->position.y;
    float distance = sqrtf(d_x * d_x + d_y * d_y);
    float distance_to_move = aircraft->speed * elapsed;

    if (distance <= distance_to_move) {
        aircraft->position = aircraft->arrival;
        aircraft->state = ARRIVED;
    } else {
        aircraft->position.x += (distance_to_move / distance) * d_x;
        aircraft->position.y += (distance_to_move / distance) * d_y;
    }
    aircraft_place_sprite(aircraft);
}

void update_aircraft(aircraft_t *aircraft, float current_time)
{
    if (aircraft->state == TAKEOFF && current_time >= aircraft->delay) {
        aircraft->state = FLYING;
        aircraft->delta_time = current_time;
    }
    if (aircraft->state == FLYING) {
        move_aircraft(aircraft, current_time - aircraft->delta_time);
        aircraft->delta_time = current_time;
    }
}
