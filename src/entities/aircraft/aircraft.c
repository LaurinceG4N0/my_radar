/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tools for manipulating aircraft_t
*/

#include "my_radar.h"

aircraft_t *create_aircraft(script_row_t *infos)
{
    aircraft_t *aircraft = malloc(sizeof(aircraft_t));

    aircraft->state = TAKEOFF;
    aircraft->texture = load_texture("./assets/img/aircraft.png");
    aircraft->sprite = create_sprite(aircraft->texture);
    if (!aircraft->sprite) {
        destroy_aircraft(aircraft);
        return NULL;
    }
    aircraft->position = (sfVector2f){(float)infos->numbers[3],
        (float)infos->numbers[3]};
    aircraft->arrival = (sfVector2f){(float)infos->numbers[3],
        (float)infos->numbers[3]};
    aircraft_set_direction(&aircraft);
    sfSprite_setPosition(aircraft->sprite, aircraft->position);
    return aircraft;
}

void aircraft_set_direction(aircraft_t **aircraft)
{
    sfVector2u texture_size;
    sfVector2f origin;
    float dir_x = (float)((*aircraft)->arrival.x - (*aircraft)->position.x);
    float dir_y = (float)((*aircraft)->arrival.y - (*aircraft)->position.y);
    float angle = (atan2f(dir_y, dir_x) * 180.0f) / M_PI;

    (*aircraft)->direction = (sfVector2f){dir_x, dir_y};
    texture_size = sfTexture_getSize((*aircraft)->texture);
    origin.x = texture_size.x / 2.0f;
    origin.y = texture_size.y / 2.0f;
    sfSprite_setOrigin((*aircraft)->sprite, origin);
    sfSprite_rotate((*aircraft)->sprite, angle);
}

void destroy_aircraft(aircraft_t *aircraft)
{
    if (!aircraft)
        return;
    if (aircraft->texture)
        sfTexture_destroy(aircraft->texture);
    if (aircraft->sprite)
        sfSprite_destroy(aircraft->sprite);
    free(aircraft);
}
