/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Header's graphics
*/

#ifndef GRAPHICS_H
    #define GRAPHICS_H
    #include "aircraft.h"
    #include "tower.h"

    #define HUD_LINES 6
    #define BAND_PERIOD 90
    #define NIGHT_W 700
    #define TWILIGHT_STEPS 24
    #define STEP_W 10
    #define BOOM_SIZE 64
    #define BOOM_FRAMES 8
    #define BOOM_TIME 0.5

typedef struct radar_s radar_t;

typedef struct night_band_s {
    sfTexture *texture;
    sfRectangleShape *rect;
} night_band_t;

typedef struct hud_s {
    sfFont *font;
    sfText *lines[HUD_LINES];
    sfRectangleShape *panel;
} hud_t;

typedef struct explosion_s {
    sfTexture *texture;
    sfRectangleShape *rect;
} explosion_t;

sfText *create_text(sfFont *font, int size, sfVector2f position);

night_band_t *create_night_band(void);
void draw_night_band(radar_t *radar, float seconds);
void destroy_night_band(night_band_t *night);

hud_t *create_hud(void);
void draw_hud(radar_t *radar, int seconds);
void destroy_hud(hud_t *hud);

void draw_tower(radar_t *radar, tower_t *tower);
void draw_tower_list(radar_t *radar, tower_list_t *list);
void draw_aircraft(radar_t *radar, aircraft_t *aircraft);
void draw_aircraft_list(radar_t *radar, aircraft_list_t *list);

explosion_t *create_explosion(void);
void draw_explosion(radar_t *radar, aircraft_t *aircraft);
void destroy_explosion(explosion_t *boom);

#endif
