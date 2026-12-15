/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** hash_position
*/

#include "macro.h"

int hash_algo(int x, int y)
{
    int res = 0;

    x *= PRIME_NB_1;
    y *= PRIME_NB_2;
    res = x ^ y;
    res %= NB_GRID;
    return res;
}
