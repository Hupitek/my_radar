/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** main
*/

#include <stdio.h>
#include "func_my_radar.h"
#include "return_macro.h"
#include "../lib/my/include/my.h"

int main(int ac, char **av)
{
    if (ac != 2) {
        display_usage();
        return ERROR_EXIT;
    }
    if (my_strlen(av[1]) < 2) {
        display_usage();
        return ERROR_EXIT;
    }
    if (my_strcmp(av[1], "-h") == 0) {
        display_h_flag();
        return SUCCESS_EXIT;
    }
    if (my_radar(av[1]) == ERROR_EXIT)
        return ERROR_EXIT;
    return SUCCESS_EXIT;
}
