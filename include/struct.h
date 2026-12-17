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

typedef enum {
    DESTROY,
    OPERATIONAL
} state_t;

typedef enum {
    ON,
    OFF
} hitbox_t;

typedef struct window_s {
    sfVideoMode video_mode;
    sfRenderWindow *wnd;
    sfEvent event;
} window_t;

typedef struct my_clock_s {
    sfClock *clock;
    sfTime time;
    sfText *timer;
    float seconds;
    float delta_time;
} my_clock_t;

typedef struct plane_s {
    sfSprite *sprite;
    sfVector2f movement;
    sfVector2f takeof;
    sfVector2f arrival;
    sfIntRect rect;
    state_t state;
    sfRectangleShape *hitbox;
    float speed;
    int delay;
} plane_t;

typedef struct tower_s {
    sfSprite *sprite;
    sfVector2f position;
    sfIntRect rect;
    sfCircleShape *hitbox;
    int radius;
} tower_t;

typedef struct background_s {
    sfTexture *texture;
    sfSprite *sprite;
} background_t;

typedef struct grid_s {
    sfRectangleShape *area;
    // unsigned int nb_circles;
    // sfCircleShape **circles;
} grid_t;

typedef struct my_radar_s {
    window_t window;
    my_clock_t clock;
    sfTexture *plane_texture;
    plane_t *plane_array;
    sfTexture *tower_texture;
    tower_t *tower_array;
    background_t background;
    hitbox_t hitbox;
    hitbox_t display;
    grid_t *hash_grid;
    sfFont *font;
} my_radar_t;

#endif /* !STRUCT_H_ */
