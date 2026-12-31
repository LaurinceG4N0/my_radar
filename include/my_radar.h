/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** my_radar's header
*/

#ifndef MY_RADAR_H
    #define MY_RADAR_H
    #include "utils.h"
    #include "core.h"
    #include "aircraft.h"
    #include "tower.h"
    #include "parser.h"
    #include "graphics.h"

typedef struct radar_s {
    sfRenderWindow *window;
    sfTexture *texture;
    sfSprite *sprite;
    sfClock *clock;
    simulation_t *sim;
    night_band_t *night;
    hud_t *hud;
    explosion_t *boom;
} radar_t;

radar_t *create_radar(script_data_t **script);
int launch_radar(script_data_t **script);
void handle_events(radar_t *radar);
void draw_radar(radar_t *radar);
void destroy_radar(radar_t *radar);

#endif
