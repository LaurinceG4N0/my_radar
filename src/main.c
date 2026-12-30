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
    int status = 0;

    if (ac != 2)
        return display_message(ac, av, ERROR_ARGS);
    if (!my_strcmp(av[1], "-h"))
        return display_message(ac, av, 0);
    status = parse_script(av[1], &script);
    if (status) {
        destroy_script(&script);
        return display_message(ac, av, status);
    }
    if (launch_radar(&script))
        status = display_message(ac, av, ERROR_RADAR);
    destroy_script(&script);
    return status;
}
