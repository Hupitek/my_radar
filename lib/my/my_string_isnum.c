/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** my_string_isnum
*/

#include "my.h"

int my_string_isnum(char *string)
{
    for (int i = 0; string[i] != '\0'; i++) {
        if (my_str_isnum(string[i]) == 0)
            return 0;
    }
    return 1;
}
