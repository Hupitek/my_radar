/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** display_tower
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

void display_towers(my_radar_t *radar)
{
    for (int i = 0; radar->tower_array[i].sprite != NULL; i++) {
        if (radar->display == ON)
            display_sprite(radar->window.wnd, radar->tower_array[i].sprite);
        if (radar->hitbox == ON)
            display_circle(radar->window.wnd, radar->tower_array[i].hitbox);
    }
}
