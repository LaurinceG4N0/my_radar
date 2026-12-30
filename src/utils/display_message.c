/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Utilities to display a message in terminal
*/

#include "my_radar.h"

int display_usage(void)
{
    my_printf("Air traffic simulation panel\n");
    my_printf("USAGE\n");
    my_printf("\t./my_radar [OPTIONS] path_to_script\n");
    my_printf("\tpath_to_script\tThe path to the script file.\n");
    my_printf("OPTIONS\n");
    my_printf("\t-h print the usage and quit.\n");
    my_printf("USER INTERACTIONS\n");
    my_printf("\t'Escape' key quit the simulation.\n");
    my_printf("\t'L' key enable/disable hitboxes and areas.\n");
    my_printf("\t'S' key enable/disable sprites.\n");
    return (0);
}

int display_message(int ac, char **av, int code)
{
    if (code == 0)
        return display_usage();
    return display_error(ac, av, code);
}
