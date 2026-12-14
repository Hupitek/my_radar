/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** read_file
*/

#include <CSFML/Graphics.h>
#include <CSFML/Graphics/Rect.h>
#include <CSFML/Graphics/RenderWindow.h>
#include <CSFML/Graphics/Sprite.h>
#include <CSFML/System/Clock.h>
#include <CSFML/System/Vector2.h>
#include <CSFML/Window.h>
#include <CSFML/System.h>
#include <CSFML/Window/Event.h>
#include <CSFML/Window/WindowBase.h>
#include <CSFML/Audio.h>
#include <time.h>
#include <stdio.h>
#include "struct.h"
#include "macro.h"
#include "return_macro.h"
#include "func_my_radar.h"

int read_file(char *file_path, my_radar_t *radar)
{
    int nb_plane = 0;
    int nb_tower = 0;

    if (count_element(file_path, &nb_plane, &nb_tower) == ERROR_EXIT)
        return ERROR_EXIT;
    radar->plane_array = malloc(sizeof(plane_t) * (nb_plane + 1));
    if (radar->plane_array == NULL)
        return ERROR_EXIT;
    radar->plane_array[nb_plane].sprite = NULL;
    radar->tower_array = malloc(sizeof(tower_t) * (nb_tower + 1));
    if (radar->tower_array == NULL)
        return ERROR_EXIT;
    radar->tower_array[nb_tower].sprite = NULL;
    if (fill_array(file_path, radar) == ERROR_EXIT)
        return ERROR_EXIT;
    return SUCCESS_EXIT;
}
