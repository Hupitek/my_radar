/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** bootstrap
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

int power(int nb, int p)
{
    for (int i = 1; i < p; i++)
        nb *= nb;
    return nb;
}

int my_random(int max)
{
    int nb = 0;

    nb = rand();
    nb %= max;
    return nb;
}

#include <stdio.h>
void init_circle(sfCircleShape *circle)
{
    int radius = my_random(100);
    sfVector2f position;

    position.x = my_random(1920 - radius);
    position.y = my_random(1080 - radius);
    sfCircleShape_setPosition(circle, position);
    sfCircleShape_setRadius(circle, radius);
    sfCircleShape_setFillColor(circle, sfTransparent);
    sfCircleShape_setOutlineColor(circle, sfRed);
    sfCircleShape_setOutlineThickness(circle, 2);
}

void init_rectangle(sfRectangleShape *rectangle, sfVector2f position, sfVector2f size)
{
    sfRectangleShape_setSize(rectangle, size);
    sfRectangleShape_setPosition(rectangle, position);
    sfRectangleShape_setFillColor(rectangle, sfTransparent);
    sfRectangleShape_setOutlineColor(rectangle, sfWhite);
    sfRectangleShape_setOutlineThickness(rectangle, 2);
}

#include <stdio.h>
int check_intersection(sfCircleShape *c1, sfCircleShape *c2)
{
    sfVector2f a1 = sfCircleShape_getPosition(c1);
    sfVector2f a2 = sfCircleShape_getPosition(c2);
    int rad1 = sfCircleShape_getRadius(c1);
    int rad2 = sfCircleShape_getRadius(c2);

    a1.x += rad1;
    a1.y += rad1;
    a2.x += rad2;
    a2.y += rad2;
    if ((((a1.x - a2.x) * (a1.x - a2.x)) + ((a1.y - a2.y) * (a1.y - a2.y))) <= ((rad1 + rad2) * (rad1 + rad2))) {
        sfCircleShape_setFillColor(c1, sfWhite);
        sfCircleShape_setFillColor(c2, sfWhite);
        return 1;
    }
    return 0;
}

int chack_rectangle(sfRectangleShape *r1, sfRectangleShape *r2)
{
    sfVector2f a1 = sfRectangleShape_getPosition(r1);
    sfVector2f a2 = sfRectangleShape_getPosition(r2);
    sfVector2f s1 = sfRectangleShape_getSize(r1);
    sfVector2f s2 = sfRectangleShape_getSize(r2);

    if ((a1.x < a2.x + s2.x && a2.x < a1.x + s1.x) && (a1.y < a2.y + s2.y && a2.y < a1.y + s1.y)) {
        sfRectangleShape_setFillColor(r1, sfWhite);
        sfRectangleShape_setFillColor(r2, sfWhite);
        return 1;
    }
    return 0;
}

int main(void)
{
    sfVideoMode video_mode = {1920, 1080, 32};
    sfRenderWindow *window = sfRenderWindow_create(video_mode,
        "My Radar", sfClose | sfResize, sfWindowed, NULL);
    sfEvent event;
    sfCircleShape **tab_circle = malloc(sizeof(sfCircleShape*) * (50 + 1));
    if (tab_circle == NULL)
        return -1;

    for (int i = 0; i < 50; i++) {
        tab_circle[i] = sfCircleShape_create();
    }
    tab_circle[50] = NULL;
    srand(time(NULL));
    for (int i = 0; tab_circle[i] != NULL; i++) {
        init_circle(tab_circle[i]);
    }
    while (sfRenderWindow_isOpen(window)) {
        sfRenderWindow_clear(window, sfBlack);
        for (int i = 0; tab_circle[i] != NULL; i++)
            for (int j = i + 1; tab_circle[j] != NULL; j++)
                check_intersection(tab_circle[i], tab_circle[j]);
        while (sfRenderWindow_pollEvent(window, &event)) {
            if (event.type == sfEvtClosed)
                sfRenderWindow_close(window);
        }
        for (int i = 0; tab_circle[i] != NULL; i++)
            sfRenderWindow_drawCircleShape(window, tab_circle[i], NULL);
        sfRenderWindow_display(window);
    }
}

// sfVector2f size1 = {40, 400};
// sfVector2f size2 = {300, 90};
// sfRectangleShape *r1 = sfRectangleShape_create();
// sfRectangleShape *r2 = sfRectangleShape_create();

// init_rectangle(r1, circle_position1, size1);
// init_rectangle(r2, circle_position2, size2);

//chack_rectangle(r1, r2);

// sfRenderWindow_drawRectangleShape(window, r1, NULL);
// sfRenderWindow_drawRectangleShape(window, r2, NULL);
