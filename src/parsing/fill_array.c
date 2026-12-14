/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** fill_array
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

static
void check_line(char *line, my_radar_t *radar, int *p_i, int *t_i)
{
    if (line[0] == 'A') {
        init_plane(radar->plane_texture, &radar->plane_array[*p_i], line);
        *p_i += 1;
    }
    if (line[0] == 'T') {
        init_tower(radar->tower_texture, &radar->tower_array[*t_i], line);
        *t_i += 1;
    }
}

int fill_array(char *path_file, my_radar_t *radar)
{
    FILE *file = fopen(path_file, "r");
    char *line = NULL;
    size_t size = 0;
    int p_i = 0;
    int t_i = 0;

    if (!file)
        return ERROR_EXIT;
    while (getline(&line, &size, file) != -1)
        check_line(line, radar, &p_i, &t_i);
    if (line != NULL)
        free(line);
    fclose(file);
    return SUCCESS_EXIT;
}
