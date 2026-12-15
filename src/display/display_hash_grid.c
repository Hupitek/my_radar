/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** display_hash_grid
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
#include "func_my_radar.h"
#include "struct.h"
#include "macro.h"

void display_hash_grid(my_radar_t *radar)
{
    if (radar->hitbox == OFF)
        return;
    for (int i = 0; radar->hash_grid[i].area != NULL; i++)
        display_rectangle(radar->window.wnd, radar->hash_grid[i].area);
}
