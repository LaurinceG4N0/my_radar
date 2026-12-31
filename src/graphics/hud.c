/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** hud
*/

#include "my_radar.h"

static sfRectangleShape *create_panel(void)
{
    sfRectangleShape *panel = sfRectangleShape_create();

    if (!panel)
        return NULL;
    sfRectangleShape_setSize(panel, (sfVector2f){280.0f, 230.0f});
    sfRectangleShape_setPosition(panel, (sfVector2f){WIN_W - 300.0f, 20.0f});
    sfRectangleShape_setFillColor(panel, (sfColor){0, 0, 0, 100});
    return panel;
}

static void set_line(sfText *text, char const *label, int value)
{
    char buffer[64] = {0};
    int len = 0;
    int divisor = 1;

    for (; label[len]; ++len)
        buffer[len] = label[len];
    while (value / divisor >= 10)
        divisor *= 10;
    for (; divisor; divisor /= 10) {
        buffer[len] = (value / divisor) % 10 + '0';
        len++;
    }
    sfText_setString(text, buffer);
}

static void count_states(aircraft_list_t *list, int *flying, int *waiting)
{
    aircraft_node_t *curr = list->head;

    for (; curr; curr = curr->next) {
        *flying += (curr->curr->state == FLYING);
        *waiting += (curr->curr->state == TAKEOFF);
    }
}

hud_t *create_hud(void)
{
    hud_t *hud = malloc(sizeof(hud_t));

    if (!hud)
        return NULL;
    *hud = (hud_t){0};
    hud->font = sfFont_createFromFile("./assets/fonts/Exo2-Bold.ttf");
    hud->panel = create_panel();
    if (!hud->font || !hud->panel) {
        destroy_hud(hud);
        return NULL;
    }
    for (int i = 0; i < HUD_LINES; ++i)
        hud->lines[i] = create_text(hud->font, i ? 20 : 26,
            (sfVector2f){WIN_W - 280.0f, i ? 40.0f + i * 34.0f : 26.0f});
    return hud;
}

void draw_hud(radar_t *radar, int seconds)
{
    char const *labels[HUD_LINES] = {"Temps : ", "En vol : ",
        "En attente : ", "Atterris : ", "Crashed : ", "Tours : "};
    int values[HUD_LINES] = {seconds, 0, 0, radar->sim->landed,
        radar->sim->crashed, (int)radar->sim->tower_list->count};

    count_states(radar->sim->aircraft_list, &values[1], &values[2]);
    sfRenderWindow_drawRectangleShape(radar->window, radar->hud->panel, NULL);
    for (int i = 0; i < HUD_LINES; ++i) {
        set_line(radar->hud->lines[i], labels[i], values[i]);
        sfRenderWindow_drawText(radar->window, radar->hud->lines[i], NULL);
    }
}

void destroy_hud(hud_t *hud)
{
    if (!hud)
        return;
    for (int i = 0; i < HUD_LINES; ++i)
        if (hud->lines[i])
            sfText_destroy(hud->lines[i]);
    if (hud->panel)
        sfRectangleShape_destroy(hud->panel);
    if (hud->font)
        sfFont_destroy(hud->font);
    free(hud);
}
