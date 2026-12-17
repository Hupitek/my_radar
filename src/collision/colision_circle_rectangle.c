/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** colision_circle_rectangle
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
#include "func_my_radar.h"
#include "struct.h"
#include "macro.h"
#include "return_macro.h"

int colision_circle_rectangle(sfRectangleShape *r, sfCircleShape *c)
{
    sfVector2f pos_c = sfCircleShape_getPosition(c);
    sfVector2f pos_r = sfRectangleShape_getPosition(r);
    sfVector2f size = sfRectangleShape_getSize(r);
    float radius = sfCircleShape_getRadius(c);
    float d_x = fabs((pos_c.x - radius) - (pos_r.x - size.x / 2));
    float d_y = fabs((pos_c.y - radius) - (pos_r.y - size.y / 2));
    double norme = sqrt((d_x * d_x) + (d_y * d_y));
 
    if (norme <= radius && norme <= radius)
        return 1;
    return 0;
}
