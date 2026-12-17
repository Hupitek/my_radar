/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** colision_rectangle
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
#include "return_macro.h"

int colision_rectangle(sfRectangleShape *r1, sfRectangleShape *r2)
{
    sfVector2f a1 = sfRectangleShape_getPosition(r1);
    sfVector2f a2 = sfRectangleShape_getPosition(r2);
    sfVector2f s1 = sfRectangleShape_getSize(r1);
    sfVector2f s2 = sfRectangleShape_getSize(r2);
    int colision = 0;

    if (a1.x < a2.x + s2.x && a2.x < a1.x + s1.x)
        colision++;
    if (a1.y < a2.y + s2.y && a2.y < a1.y + s1.y)
        colision++;
    if (colision == 2)
        return 1;
    return 0;
}
