/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Utilities for handling errors
*/

#include "my_radar.h"

int display_usage(void)
{
    my_printf("Air traffic simulation panel\n");
    my_printf("USAGE\n");
    my_printf("\t./my_radar [OPTIONS] path_to_script\n");
    my_printf("OPTIONS\n");
    my_printf("\t-h print the usage and quit.\n");
    my_printf("USER INTERACTIONS\n");
    my_printf("\t'L' key enable/disable hitboxes and areas.\n");
    my_printf("\t'S' key enable/disable sprites.\n");
    my_printf("LIMITATION\n");
    my_printf("\tCannot load a file with more than 12000 lines.\n");
    return (1);
}

int handle_arguments(int ac, char **av)
{
    if (ac != 2)
        return (84);
    if (!my_strcmp(av[1], "-h"))
        return display_usage();
    return (0);
}
