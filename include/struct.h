/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** struct
*/

#ifndef STRUCT_H_
    #define STRUCT_H_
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

typedef struct window_s {
    sfVideoMode video_mode;
    sfRenderWindow *wnd;
    sfEvent event;
} window_t;

typedef struct my_clock_s {
    sfClock *clock;
    sfTime time;
    float miliseconds;
} my_clock_t;

typedef struct plane_s {
    sfSprite *sprite;
    sfVector2f movement;
    sfVector2f base;
    sfVector2f arrival;
    sfIntRect rect;
    int speed;
    int delay;
    int is_alive;
} plane_t;

typedef struct tower_s {
    sfSprite *sprite;
    sfVector2f base;
    sfIntRect rect;
    int radius;
} tower_t;

typedef struct background_s {
    sfTexture *texture;
    sfSprite *sprite;
} background_t;

typedef struct my_radar_s {
    window_t window;
    my_clock_t clock;
    sfTexture *plane_texture;
    plane_t *plane_array;
    sfTexture *tower_texture;
    tower_t *tower_array;
    background_t background;
} my_radar_t;

#endif /* !STRUCT_H_ */
