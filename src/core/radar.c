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

static void update_radar(radar_t *radar)
{
    sfTime elapsed = sfClock_getElapsedTime(radar->clock);

    update_simulation(radar->sim, elapsed.microseconds / 1e6);
}

int launch_radar(script_data_t **script)
{
    radar_t *radar = create_radar(script);

    if (!radar)
        return (1);
    sfRenderWindow_setFramerateLimit(radar->window, FPS);
    while (sfRenderWindow_isOpen(radar->window)) {
        handle_events(radar);
        update_radar(radar);
        draw_radar(radar);
    }
    destroy_radar(radar);
    return (0);
}

void draw_radar(radar_t *radar)
{
    sfRenderWindow_clear(radar->window, sfBlack);
    sfRenderWindow_drawSprite(radar->window, radar->sprite, NULL);
    draw_tower_list(radar, radar->sim->tower_list);
    draw_aircraft_list(radar, radar->sim->aircraft_list);
    sfRenderWindow_display(radar->window);
}

void destroy_radar(radar_t *radar)
{
    if (!radar)
        return;
    if (radar->window)
        sfRenderWindow_destroy(radar->window);
    if (radar->texture)
        sfTexture_destroy(radar->texture);
    if (radar->sprite)
        sfSprite_destroy(radar->sprite);
    if (radar->clock)
        sfClock_destroy(radar->clock);
    if (radar->sim)
        destroy_simulation(radar->sim);
    free(radar);
}
