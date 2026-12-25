/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** init_CSFML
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
#include "struct.h"
#include "macro.h"

static
void init_window(window_t *window)
{
    window->video_mode.bitsPerPixel = WINDOW_BPP;
    window->video_mode.size.x = WINDOW_WIDTH;
    window->video_mode.size.y = WINDOW_HEIGHT;
    window->wnd = sfRenderWindow_create(window->video_mode,
        "My_Radar", sfClose | sfResize, sfWindowed, NULL);
    sfRenderWindow_setFramerateLimit(window->wnd, 60);
}

static
void init_clock(sfFont *font, my_clock_t *clock)
{
    sfVector2f pos_text;

    clock->clock = sfClock_create();
    clock->seconds = 0;
    clock->delta_time = 0;
    clock->timer = sfText_create(font);
    sfText_setCharacterSize(clock->timer, SIZE_CARAC);
    pos_text.x = POS_X_TIMER;
    pos_text.y = POS_Y_TIMER;
    sfText_setPosition(clock->timer, pos_text);
}

static
void init_background(background_t *background)
{
    background->texture = sfTexture_createFromFile(BACKGROUND_PATH, NULL);
    background->sprite = sfSprite_create(background->texture);
    sfSprite_setTexture(background->sprite, background->texture, true);
}

void init_csfml(my_radar_t *radar)
{
    radar->font = sfFont_createFromFile(FONT_PATH);
    init_window(&radar->window);
    init_clock(radar->font, &radar->clock);
    init_background(&radar->background);
    radar->plane_texture = sfTexture_createFromFile(PLANE_SPRITE_PATH, NULL);
    radar->plane_array = NULL;
    radar->tower_texture = sfTexture_createFromFile(TOWER_SPRITE_PATH, NULL);
    radar->tower_array = NULL;
    radar->hitbox = OFF;
    radar->display = ON;
}
