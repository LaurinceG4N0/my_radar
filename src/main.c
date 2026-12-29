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
    int check = handle_arguments(ac, av);

    if (check != 0)
        return (check == 84 ? 84 : 0);
    radar = create_radar(av[1]);
    if (!radar)
        return (84);
    destroy_radar(radar);
    return (0);
}
