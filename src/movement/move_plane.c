/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** move_plane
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
#include "struct.h"
#include "macro.h"
#include "return_macro.h"
#include "func_my_radar.h"
#include "../../lib/my/include/my.h"

static
int compare_vector(sfVector2f *v1, sfVector2f *v2)
{
    int count = 0;

    if (v1->x > v2->x - 10 && v1->x < v2->x + 10)
        count++;
    if (v1->y > v2->y - 10 && v1->y < v2->y + 10)
        count++;
    if (count == 2)
        return 0;
    return 1;
}

void aply_movement(plane_t *plane, my_clock_t *clock)
{
    sfVector2f pos;
    sfVector2f move;

    if (plane->state == OPERATIONAL) {
        pos = sfSprite_getPosition(plane->sprite);
        if (compare_vector(&pos, &plane->arrival) != 0) {
            move = plane->movement;
            move.x *= plane->speed * clock->delta_time;
            move.y *= plane->speed * clock->delta_time;
            sfSprite_move(plane->sprite, move);
            pos = sfSprite_getPosition(plane->sprite);
            sfRectangleShape_setPosition(plane->hitbox, pos);
        } else {
            plane->state = DESTROY;
            destroy_sprite(plane->sprite);
            destroy_rectangle(plane->hitbox);
        }
    }
}

void move_plane(my_radar_t *radar)
{
    for (int i = 0; radar->plane_array[i].sprite != NULL; i++) {
        if (radar->plane_array[i].delay <= radar->clock.seconds)
            aply_movement(&radar->plane_array[i], &radar->clock);
    }
}
