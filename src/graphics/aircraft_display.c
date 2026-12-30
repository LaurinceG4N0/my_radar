/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tools for displaying aircraft
*/

#include "my_radar.h"

sfVector2f calculate_offset(aircraft_t *aircraft, float elapsed)
{
    sfVector2f offset;
    sfVector2f current = sfSprite_getPosition(aircraft->sprite);
    float d_x = aircraft->arrival.x - current.x;
    float d_y = aircraft->arrival.y - current.y;
    float distance = sqrtf(d_x * d_x + d_y * d_y);
    float distance_to_move = aircraft->speed * elapsed;

    if (distance <= distance_to_move) {
        offset = (sfVector2f){d_x, d_y};
        aircraft->state = ARRIVED;
    } else {
        offset.x = (distance_to_move / distance) * d_x;
        offset.y = (distance_to_move / distance) * d_y;
    }
    return offset;
}

void update_aircraft(radar_t *radar, aircraft_t *aircraft)
{
    sfVector2f offset;
    sfTime elapsed = sfClock_getElapsedTime(radar->clock);
    float current_time = elapsed.microseconds / 1e6;
    float delta = 0.0f;

    if (aircraft->state == TAKEOFF && current_time < aircraft->delay)
        return;
    if (aircraft->state == TAKEOFF && current_time >= aircraft->delay) {
        aircraft->state = FLYING;
        aircraft->delta_time = current_time;
    }
    if (aircraft->state == FLYING) {
        delta = current_time - aircraft->delta_time;
        offset = calculate_offset(aircraft, delta);
        sfSprite_move(aircraft->sprite, offset);
        aircraft->delta_time = current_time;
    }
    if (aircraft->state == ARRIVED)
        radar->sim->landed++;
}

void draw_aircraft(radar_t *radar, aircraft_t *aircraft)
{
    if (radar->sim->show_sprite)
        sfRenderWindow_drawSprite(radar->window, aircraft->sprite, NULL);
}

void draw_aircraft_list(radar_t *radar, aircraft_list_t *list)
{
    aircraft_node_t *curr = list->head;

    for (; curr; curr = curr->next) {
        update_aircraft(radar, curr->curr);
        draw_aircraft(radar, curr->curr);
    }
}
