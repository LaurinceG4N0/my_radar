/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** The main file
*/

#include "my_radar.h"

int main(int ac, char **av)
{
    script_data_t *script = NULL;

    if (ac != 2)
        return (84);
    if (!my_strcmp(av[1], "-h"))
        return display_message(ac, av, 0);
    if (parse_script(av[1], &script)) {
        destroy_script(&script);
        return display_message(ac, av, 1);
    }
    if (launch_radar(&script)) {
        destroy_script(&script);
        return (84);
    }
    destroy_script(&script);
    return (0);
}
