/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** my_radar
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
#include "return_macro.h"

int my_radar(char *file_path)
{
    my_radar_t radar = {0};

    init_csfml(&radar);
    sfClock_start(radar.clock.clock);
    if (read_file(file_path, &radar) == ERROR_EXIT)
        return ERROR_EXIT;
    while (sfRenderWindow_isOpen(radar.window.wnd)) {
        sfRenderWindow_clear(radar.window.wnd, sfBlack);
        game_menu(&radar);
        sfRenderWindow_display(radar.window.wnd);
    }
    destroy_all(&radar);
    return SUCCESS_EXIT;
}
