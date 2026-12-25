/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** destroy_all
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

void destroy_all(my_radar_t *radar)
{
    destroy_window(radar->window.wnd);
    destroy_clock(radar->clock.clock);
    destroy_sprite(radar->background.sprite);
    sfTexture_destroy(radar->background.texture);
    sfTexture_destroy(radar->plane_texture);
    sfTexture_destroy(radar->tower_texture);
    sfFont_destroy(radar->font);
    sfText_destroy(radar->clock.timer);
    destroy_planes(radar->plane_array);
    for (int i = 0; radar->tower_array[i].sprite != NULL; i++) {
        destroy_sprite(radar->tower_array[i].sprite);
        destroy_circle(radar->tower_array[i].hitbox);
    }
    free(radar->tower_array);
}
