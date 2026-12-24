/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** my_printf
*/

#include "my_radar.h"

int my_putchar(char c)
{
    return write(1, &c, 1);
}

int my_putstr(char const *str, int counter)
{
    int indice = 0;

    if (!str)
        return my_putstr("(null)", counter);
    while (str[indice] != '\0') {
        counter += my_putchar(str[indice]);
        indice++;
    }
    return counter;
}

int my_put_nbr(int nb, int counter)
{
    if (nb < 0) {
        counter += my_putchar(45);
        nb *= -1;
    }
    if (nb >= 10)
        counter = my_put_nbr(nb / 10, counter);
    counter += my_putchar((nb % 10) + 48);
    return counter;
}

static int my_put_arg(int type, va_list params, int counter)
{
    if (type == 0)
        return my_put_nbr(va_arg(params, int), counter);
    if (type == 1)
        return my_putstr(va_arg(params, char *), counter);
    if (type == 2) {
        counter += my_putchar(va_arg(params, int));
        return counter;
    }
    if (type == 3) {
        counter += my_putchar(37);
        return counter;
    }
    return counter;
}

static int my_convert_flag(char flag)
{
    char *types = "dsc%";
    int indice = 0;

    if (flag == 'i')
        return (0);
    while (types[indice] != '\0') {
        if (types[indice] == flag)
            return indice;
        indice++;
    }
    return (-1);
}

static int my_handle_flag(char flag, va_list params)
{
    int type = my_convert_flag(flag);

    if (type == -1) {
        my_putchar(37);
        return my_putchar(flag) + 1;
    }
    return my_put_arg(type, params, 0);
}

static int my_process_format(const char *format, va_list params)
{
    int indice = 0;
    int counter = 0;
    char flag;

    while (format[indice] != '\0') {
        if (format[indice] == 37) {
            indice++;
            flag = format[indice];
            counter += my_handle_flag(flag, params);
        } else {
            counter += my_putchar(format[indice]);
        }
        indice++;
    }
    return counter;
}

int my_printf(const char *format, ...)
{
    va_list params;
    int counter = 0;

    if (!format)
        return (-1);
    va_start(params, format);
    counter = my_process_format(format, params);
    va_end(params);
    return counter;
}
