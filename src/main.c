/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** The main file
*/

#include "my_radar.h"

int main(int ac, char **av)
{
    radar_t *radar = NULL;
    script_data_t *script = NULL;

    if (ac != 2)
        return (84);
    if (!my_strcmp(av[1], "-h"))
        return display_message(ac, av, 0);
    if (parse_script(av[1], &script)) {
        destroy_script(&script);
        return display_message(ac, av, 1);
    }
    radar = create_radar(&script);
    destroy_script(&script);
    if (!radar)
        return (84);
    destroy_radar(radar);
    return (0);
}
