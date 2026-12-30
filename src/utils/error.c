/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** Utilities for handling errors
*/

#include "my_radar.h"

static void my_puterr(const char *str)
{
    write(2, str, my_strlen(str));
}

static void my_puterr_nbr(int nb)
{
    char digit = (nb % 10) + '0';

    if (nb >= 10)
        my_puterr_nbr(nb / 10);
    write(2, &digit, 1);
}

static void display_script_error(const char *script, const char *reason)
{
    my_puterr("./my_radar: the script ");
    my_puterr(script);
    my_puterr(reason);
}

int display_error(int ac, char **av, int code)
{
    if (code == ERROR_ARGS) {
        my_puterr("./my_radar: bad arguments: ");
        my_puterr_nbr(ac > 0 ? ac - 1 : 0);
        my_puterr(" given but 1 is required\n");
    }
    if (code == ERROR_FILE_OPEN)
        display_script_error(av[1], " can't be opened\n");
    if (code == ERROR_PARSE_DATA)
        display_script_error(av[1], " is incorrect\n");
    if (code == ERROR_RADAR)
        my_puterr("./my_radar: can't start the window or load the assets\n");
    my_puterr("retry with -h\n");
    return (84);
}
