/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tools for manipulating aircraft_t
*/

#include "my_radar.h"

aircraft_t *init_aircraft()
{
    aircraft_t *aircraft = malloc(sizeof(aircraft_t));

    if (!aircraft)
        return NULL;
    aircraft->state = TAKEOFF;
    aircraft->texture = NULL;
    aircraft->sprite = NULL;
    aircraft->rect = NULL;
    aircraft->speed = 0.0f;
    aircraft->delay = 0.0f;
    aircraft->delta_time = 0.0f;
    return aircraft;
}

static void aircraft_set_data(aircraft_t *aircraft, script_row_t *infos)
{
    aircraft->position = (sfVector2f){(float)infos->numbers[0],
        (float)infos->numbers[1]};
    aircraft->arrival = (sfVector2f){(float)infos->numbers[2],
        (float)infos->numbers[3]};
    aircraft->speed = (float)infos->numbers[4];
    aircraft->delay = (float)infos->numbers[5];
}

static void aircraft_set_hitbox(sfRectangleShape *rect)
{
    sfRectangleShape_setSize(rect, (sfVector2f){HITBOX, HITBOX});
    sfRectangleShape_setFillColor(rect, (sfColor){0, 0, 0, 90});
    sfRectangleShape_setOutlineColor(rect, (sfColor){57, 255, 20, 255});
    sfRectangleShape_setOutlineThickness(rect, 2.0f);
}

aircraft_t *create_aircraft(script_row_t *infos)
{
    aircraft_t *aircraft = init_aircraft();

    if (!aircraft)
        return NULL;
    aircraft->texture = load_texture("./assets/img/aircraft.png");
    aircraft->sprite = create_sprite(aircraft->texture);
    aircraft->rect = sfRectangleShape_create();
    if (!aircraft->sprite || !aircraft->rect) {
        destroy_aircraft(aircraft);
        return NULL;
    }
    aircraft_set_data(aircraft, infos);
    aircraft_set_hitbox(aircraft->rect);
    aircraft_set_direction(&aircraft);
    aircraft_place_sprite(aircraft);
    return aircraft;
}

void aircraft_set_direction(aircraft_t **aircraft)
{
    float dir_x = (*aircraft)->arrival.x - (*aircraft)->position.x;
    float dir_y = (*aircraft)->arrival.y - (*aircraft)->position.y;
    float angle = atan2f(dir_y, dir_x);
    float half_w = PLANE_W / 2.0f;
    float half_h = PLANE_H / 2.0f;

    (*aircraft)->direction = (sfVector2f){dir_x, dir_y};
    (*aircraft)->offset.x = cosf(angle) * half_w - sinf(angle) * half_h;
    (*aircraft)->offset.y = sinf(angle) * half_w + cosf(angle) * half_h;
    sfSprite_rotate((*aircraft)->sprite, (angle * 180.0f) / M_PI);
}

void destroy_aircraft(aircraft_t *aircraft)
{
    if (!aircraft)
        return;
    if (aircraft->texture)
        sfTexture_destroy(aircraft->texture);
    if (aircraft->sprite)
        sfSprite_destroy(aircraft->sprite);
    if (aircraft->rect)
        sfRectangleShape_destroy(aircraft->rect);
    free(aircraft);
}
