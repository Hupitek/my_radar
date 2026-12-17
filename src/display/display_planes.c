/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** display_planes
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

void display_planes(my_radar_t *radar)
{
    int delay = 0;
    float second = 0;
    int state = 0;
    int nb_alive = 0;
    hitbox_t display = 0;

    for (int i = 0; radar->plane_array[i].sprite != NULL; i++) {
        delay = radar->plane_array[i].delay;
        second = radar->clock.seconds;
        state = radar->plane_array[i].state;
        display = radar->display;
        if (state == OPERATIONAL)
            nb_alive++;
        if (state == OPERATIONAL && delay <= second && display == ON)
            display_sprite(radar->window.wnd, radar->plane_array[i].sprite);
        if (radar->hitbox == ON && delay <= second && state == OPERATIONAL)
            display_rectangle(radar->window.wnd, radar->plane_array[i].hitbox);
    }
    if (nb_alive == 0)
        sfRenderWindow_close(radar->window.wnd);
}
