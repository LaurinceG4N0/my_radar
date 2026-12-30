/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Tools for the core radar_t
*/

#include "my_radar.h"

radar_t *create_radar(script_data_t **script)
{
    radar_t *radar = malloc(sizeof(radar_t));

    if (!radar)
        return NULL;
    radar->window = create_window("MY_RADAR", WIN_W, WIN_H);
    radar->texture = load_texture("./assets/img/world_map.jpg");
    radar->sprite = create_sprite(radar->texture);
    radar->clock = sfClock_create();
    radar->sim = create_simulation(script);
    if (!radar->window || !radar->sim || !radar->sprite
        || !radar->clock) {
        destroy_radar(radar);
        return NULL;
    }
    return radar;
}

void destroy_radar(radar_t *radar)
{
    if (!radar)
        return;
    if (radar->window)
        sfRenderWindow_close(radar->window);
    if (radar->sim)
        destroy_simulation(radar->sim);
    free(radar);
}
