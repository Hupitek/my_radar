/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** main
*/

#include "func_my_radar.h"
#include "return_macro.h"

int main(int ac, char **av)
{
    if (my_radar(ac, av) == ERROR_EXIT)
        return ERROR_EXIT;
    return SUCCESS_EXIT;
}
