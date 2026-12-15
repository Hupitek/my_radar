/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** game_menu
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
#include "func_my_radar.h"
#include "struct.h"
#include "macro.h"

void game_menu(my_radar_t *radar)
{
    sfVector2f pos;

    while (sfRenderWindow_pollEvent(radar->window.wnd, &radar->window.event))
        analyse_events_game(radar);
    display_game(radar);
    for (int i = 0; radar->plane_array[i].sprite != NULL; i++) {
        pos = sfSprite_getPosition(radar->plane_array[i].sprite);
        // printf("case: %d\n", hash_algo((int)pos.x, (int)pos.y));
    }
}
