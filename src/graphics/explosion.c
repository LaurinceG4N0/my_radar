/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Explosion spritesheet
*/

#include "my_radar.h"

explosion_t *create_explosion(void)
{
    explosion_t *boom = malloc(sizeof(explosion_t));

    if (!boom)
        return NULL;
    boom->texture = load_texture("./assets/img/explosion.png");
    boom->rect = sfRectangleShape_create();
    if (!boom->texture || !boom->rect) {
        destroy_explosion(boom);
        return NULL;
    }
    sfRectangleShape_setSize(boom->rect,
        (sfVector2f){BOOM_SIZE, BOOM_SIZE});
    sfRectangleShape_setTexture(boom->rect, boom->texture, sfFalse);
    return boom;
}

void draw_explosion(radar_t *radar, aircraft_t *aircraft)
{
    sfTime now = sfClock_getElapsedTime(radar->clock);
    float elapsed = now.microseconds / 1e6 - aircraft->delta_time;
    int frame = elapsed / BOOM_TIME * BOOM_FRAMES;

    if (frame < 0 || frame >= BOOM_FRAMES)
        return;
    sfRectangleShape_setTextureRect(radar->boom->rect,
        (sfIntRect){frame * BOOM_SIZE, 0, BOOM_SIZE, BOOM_SIZE});
    sfRectangleShape_setPosition(radar->boom->rect, (sfVector2f){
        aircraft->position.x - BOOM_SIZE / 2.0f,
        aircraft->position.y - BOOM_SIZE / 2.0f});
    sfRenderWindow_drawRectangleShape(radar->window, radar->boom->rect, NULL);
}

void destroy_explosion(explosion_t *boom)
{
    if (!boom)
        return;
    if (boom->rect)
        sfRectangleShape_destroy(boom->rect);
    if (boom->texture)
        sfTexture_destroy(boom->texture);
    free(boom);
}
