/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** init_tower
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

static
void init_tower_data(tower_t *tower, char *line)
{
    char **arg = my_str_to_word_array(line);

    tower->position.x = my_getnbr(arg[1]);
    tower->position.y = my_getnbr(arg[2]);
    tower->radius = my_getnbr(arg[3]);
    free(arg);
}

static
void init_hitbox(tower_t *tower)
{
    sfVector2f pos;

    pos.x = tower->position.x - tower->radius + 10;
    pos.y = tower->position.y - tower->radius + 10;
    tower->hitbox = sfCircleShape_create();
    sfCircleShape_setPosition(tower->hitbox, pos);
    sfCircleShape_setRadius(tower->hitbox, tower->radius);
    sfCircleShape_setFillColor(tower->hitbox, sfTransparent);
    sfCircleShape_setOutlineColor(tower->hitbox, sfBlue);
    sfCircleShape_setOutlineThickness(tower->hitbox, 2);
}

void init_tower(sfTexture *texture, tower_t *tower, char *line)
{
    init_tower_data(tower, line);
    init_hitbox(tower);
    tower->sprite = sfSprite_create(texture);
    init_rect(&tower->rect);
    sfSprite_setTextureRect(tower->sprite, tower->rect);
    sfSprite_setPosition(tower->sprite, tower->position);
}
