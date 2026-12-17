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
#include <math.h>
#include <stdio.h>
#include "struct.h"
#include "macro.h"
#include "return_macro.h"
#include "../../lib/my/include/my.h"

static
void init_movement(plane_t *plane)
{
    sfVector2f distance;
    double norme = 0;

    distance.x = plane->arrival.x - plane->takeof.x;
    distance.y = plane->arrival.y - plane->takeof.y;
    norme = sqrt((distance.x * distance.x) + (distance.y * distance.y));
    plane->movement.x = (float)(distance.x / norme);
    plane->movement.y = (float)(distance.y / norme);
}

static
void init_plane_data(plane_t *plane, char *line)
{
    char **arg = my_str_to_word_array(line);

    plane->takeof.x = my_getnbr(arg[1]);
    plane->takeof.y = my_getnbr(arg[2]);
    plane->arrival.x = my_getnbr(arg[3]);
    plane->arrival.y = my_getnbr(arg[4]);
    plane->delay = my_getnbr(arg[6]);
    plane->speed = my_getnbr(arg[5]);
    free(arg);
}

static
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
    // sfVector2f distance;
    // double rotation = 0;

    init_plane_data(plane, line);
    init_hitbox(plane);
    init_movement(plane);
    // distance.x = plane->arrival.x - plane->takeof.x;
    // distance.y = plane->arrival.y - plane->takeof.y;
    // rotation = atan2(distance.x, distance.y) * (180.0 / M_PI);
    plane->sprite = sfSprite_create(texture);
    plane->state = OPERATIONAL;
    sfSprite_setPosition(plane->sprite, plane->takeof);
    // sfSprite_setRotation(plane->sprite, rotation);
}
