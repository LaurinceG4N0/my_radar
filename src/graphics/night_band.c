/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** night_band
*/

#include "my_radar.h"

static void draw_part(radar_t *radar, int x, int width)
{
    sfRectangleShape *rect = radar->night->rect;

    sfRectangleShape_setPosition(rect, (sfVector2f){x, 0.0f});
    sfRectangleShape_setSize(rect, (sfVector2f){width, WIN_H});
    sfRectangleShape_setTextureRect(rect, (sfIntRect){x, 0, width, WIN_H});
    sfRenderWindow_drawRectangleShape(radar->window, rect, NULL);
}

static void draw_strip(radar_t *radar, int x, int width)
{
    int start = ((x % WIN_W) + WIN_W) % WIN_W;
    int first = (start + width > WIN_W) ? WIN_W - start : width;

    draw_part(radar, start, first);
    if (width > first)
        draw_part(radar, 0, width - first);
}

night_band_t *create_night_band(void)
{
    night_band_t *night = malloc(sizeof(night_band_t));

    if (!night)
        return NULL;
    night->texture = load_texture("./assets/img/world_map_night.jpg");
    night->rect = sfRectangleShape_create();
    if (!night->texture || !night->rect) {
        destroy_night_band(night);
        return NULL;
    }
    sfRectangleShape_setTexture(night->rect, night->texture, sfTrue);
    return night;
}

void draw_night_band(radar_t *radar, float seconds)
{
    int x = WIN_W - (int)(seconds * WIN_W / BAND_PERIOD) % WIN_W;
    sfColor color = sfWhite;

    sfRectangleShape_setFillColor(radar->night->rect, color);
    draw_strip(radar, x, NIGHT_W);
    for (int i = 1; i <= TWILIGHT_STEPS; ++i) {
        color.a = 255 * (TWILIGHT_STEPS + 1 - i) / (TWILIGHT_STEPS + 1);
        sfRectangleShape_setFillColor(radar->night->rect, color);
        draw_strip(radar, x - i * STEP_W, STEP_W);
        draw_strip(radar, x + NIGHT_W + (i - 1) * STEP_W, STEP_W);
    }
}

void destroy_night_band(night_band_t *night)
{
    if (!night)
        return;
    if (night->rect)
        sfRectangleShape_destroy(night->rect);
    if (night->texture)
        sfTexture_destroy(night->texture);
    free(night);
}
