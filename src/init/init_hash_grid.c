/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** init_hash_grid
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
#include <math.h>
#include "macro.h"
#include "return_macro.h"
#include "struct.h"

static
void init_rectangle(sfRectangleShape *rect, sfVector2f *pos, sfVector2f *size)
{
    sfRectangleShape_setSize(rect, *size);
    sfRectangleShape_setPosition(rect, *pos);
    sfRectangleShape_setFillColor(rect, sfTransparent);
    sfRectangleShape_setOutlineColor(rect, sfRed);
    sfRectangleShape_setOutlineThickness(rect, 1);
}

static
void init_rect_grid(sfRectangleShape *rect, int nb_rect, int id_rect)
{
    sfVector2f size;
    sfVector2f pos;
    int col = id_rect;
    int line = 0;

    while (col >= sqrt(nb_rect)) {
        col -= sqrt(nb_rect);
        line++;
    }
    size.x = WINDOW_WIDTH / (nb_rect / sqrt(nb_rect));
    size.y = WINDOW_HEIGHT / (nb_rect / sqrt(nb_rect));
    pos.x = size.x * col;
    pos.y = size.y * line;
    init_rectangle(rect, &pos, &size);
}

int init_hash_grid(my_radar_t *radar)
{
    radar->hash_grid = NULL;
    radar->hash_grid = malloc(sizeof(grid_t) * (NB_GRID + 1));
    if (radar->hash_grid == NULL)
        return ERROR_EXIT;
    for (int i = 0; i < NB_GRID; i++) {
        radar->hash_grid[i].area = sfRectangleShape_create();
        init_rect_grid(radar->hash_grid[i].area, NB_GRID, i);
    }
    radar->hash_grid[NB_GRID].area = NULL;
    return SUCCESS_EXIT;
}
