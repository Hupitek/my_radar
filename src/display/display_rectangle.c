/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** display_rectangle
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

void display_rectangle(sfRenderWindow *window, sfRectangleShape *rectangle)
{
    if (rectangle)
        sfRenderWindow_drawRectangleShape(window, rectangle, NULL);
}
