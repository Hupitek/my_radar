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
#include <unistd.h>
#include "func_my_radar.h"
#include "struct.h"
#include "macro.h"

static
void set_clock(my_radar_t *radar)
{
    radar->clock.time = sfClock_getElapsedTime(radar->clock.clock);
    radar->clock.delta_time = sfTime_asSeconds(radar->clock.time);
    radar->clock.delta_time -= radar->clock.seconds;
    radar->clock.seconds = sfTime_asSeconds(radar->clock.time);
}

void game_menu(my_radar_t *radar)
{
    set_clock(radar);
    naive_check(radar);
    while (sfRenderWindow_pollEvent(radar->window.wnd, &radar->window.event))
        analyse_events_game(radar);
    display_game(radar);
    move_plane(radar);
}
