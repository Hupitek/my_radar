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

void init_tower(sfTexture *texture, tower_t *tower, char *line)
{
    char **arg = my_str_to_word_array(line);

    tower->base.x = my_getnbr(arg[1]);
    tower->base.y = my_getnbr(arg[2]);
    tower->radius = my_getnbr(arg[3]);
    tower->sprite = sfSprite_create(texture);
    init_rect(&tower->rect);
    sfSprite_setTextureRect(tower->sprite, tower->rect);
    sfSprite_setPosition(tower->sprite, tower->base);
}
