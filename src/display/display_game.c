/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** display_game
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

void display_game(my_radar_t *radar)
{
    display_background(&radar->window, &radar->background);
    display_planes(radar);
    display_towers(radar);
    draw_nb(radar->window.wnd, radar->clock.timer, (int)radar->clock.seconds);
}
