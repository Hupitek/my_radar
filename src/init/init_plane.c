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

void init_plane_data(plane_t *plane, char *line)
{
    char **arg = my_str_to_word_array(line);

    plane->takeof.x = my_getnbr(arg[1]);
    plane->takeof.y = my_getnbr(arg[2]);
    plane->arrival.x = my_getnbr(arg[3]);
    plane->arrival.y = my_getnbr(arg[4]);
    plane->speed = my_getnbr(arg[5]);
    plane->delay = my_getnbr(arg[6]);
    free(arg);
}

void init_hitbox(plane_t *plane)
{
    sfVector2f size;
    sfVector2f pos;

    size.x = 20;
    size.y = 20;
    pos.x = plane->takeof.x;
    pos.y = plane->takeof.y;
    plane->hitbox = sfRectangleShape_create();
    sfRectangleShape_setSize(plane->hitbox, size);
    sfRectangleShape_setPosition(plane->hitbox, pos);
    sfRectangleShape_setFillColor(plane->hitbox, sfTransparent);
    sfRectangleShape_setOutlineColor(plane->hitbox, sfBlue);
    sfRectangleShape_setOutlineThickness(plane->hitbox, 2);
}

void init_plane(sfTexture *texture, plane_t *plane, char *line)
{
    init_plane_data(plane, line);
    init_hitbox(plane);
    plane->sprite = sfSprite_create(texture);
    plane->state = OPERATIONAL;
    init_rect(&plane->rect);
    sfSprite_setTextureRect(plane->sprite, plane->rect);
    sfSprite_setPosition(plane->sprite, plane->takeof);
}
