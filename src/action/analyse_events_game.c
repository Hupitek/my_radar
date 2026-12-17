/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** analyse_events_game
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

void analyse_events_game(my_radar_t *radar)
{
    if (radar->window.event.type == sfEvtClosed)
        sfRenderWindow_close(radar->window.wnd);
    if (radar->window.event.key.scancode == sfScanL)
        manage_hitbox(radar);
    if (radar->window.event.key.scancode == sfScanS)
        manage_display(radar);
}
