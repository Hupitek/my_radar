/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** init_plane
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
#include "return_macro.h"
#include "../../lib/my/include/my.h"

static
void init_rect(sfIntRect *rect)
{
    rect->position.x = 0;
    rect->position.y = 0;
    rect->size.x = 20;
    rect->size.y = 20;
}

void init_plane(sfTexture *texture, plane_t *plane, char *line)
{
    char **arg = my_str_to_word_array(line);

    plane->base.x = my_getnbr(arg[1]);
    plane->base.y = my_getnbr(arg[2]);
    plane->arrival.x = my_getnbr(arg[3]);
    plane->arrival.y = my_getnbr(arg[4]);
    plane->speed = my_getnbr(arg[5]);
    plane->delay = my_getnbr(arg[6]);
    plane->sprite = sfSprite_create(texture);
    init_rect(&plane->rect);
    sfSprite_setTextureRect(plane->sprite, plane->rect);
    sfSprite_setPosition(plane->sprite, plane->base);
    free(arg);
}
