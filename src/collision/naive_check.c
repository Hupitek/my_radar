/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** naive_check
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

void manage_colision(plane_t *p1, plane_t *p2, tower_t *tower_array)
{
    if (p1->state == DESTROY || p2->state == DESTROY)
        return;
    for (int i = 0; tower_array[i].sprite != NULL; i++) {
        if (colision_circle_rectangle(p1->hitbox, tower_array[i].hitbox) == 1) {
            printf("sa touche\n");
            return;
        }
        if (colision_circle_rectangle(p2->hitbox, tower_array[i].hitbox) == 1) {
            printf("sa touche\n");
            return;
        }
    }
    if (colision_rectangle(p1->hitbox, p2->hitbox) == 1) {
        destroy_sprite(p1->sprite);
        destroy_sprite(p2->sprite);
        destroy_rectangle(p1->hitbox);
        destroy_rectangle(p2->hitbox);
        p1->state = DESTROY;
        p2->state = DESTROY;
    }
    return;
}

void naive_check(my_radar_t *radar)
{
    tower_t *tower_array = radar->tower_array;
    plane_t p1;
    plane_t p2;

    for (int i = 0; radar->plane_array[i].sprite != NULL; i++) {
        p1 = radar->plane_array[i];
        for (int j = i + 1; radar->plane_array[j].sprite != NULL; j++) {
            p2 = radar->plane_array[j];
            manage_colision(&p1, &p2, tower_array);
        }
    }
}
