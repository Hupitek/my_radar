/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** destroy_planes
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

void destroy_planes(plane_t *plane_array)
{
    if (!plane_array)
        return;
    for (int i = 0; plane_array[i].sprite != NULL; i++) {
        if (plane_array[i].state == OPERATIONAL) {
            destroy_sprite(plane_array[i].sprite);
            destroy_rectangle(plane_array[i].hitbox);
        }
    }
    free(plane_array);
}
