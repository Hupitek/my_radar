/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** func_my_radar
*/

#ifndef FUNC_MY_RADAR_H_
    #define FUNC_MY_RADAR_H_
    #include "struct.h"

int my_radar(char *file_path);
void analyse_events_game(my_radar_t *radar);
unsigned int hash_algo(int x, int y);
void manage_display(my_radar_t *radar);
void manage_hitbox(my_radar_t *radar);
int colision_circle_rectangle(sfRectangleShape *r, sfCircleShape *c);
int colision_rectangle(sfRectangleShape *r1, sfRectangleShape *r2);
void naive_check(my_radar_t *radar);
void destroy_all(my_radar_t *radar);
void destroy_circle(sfCircleShape *circle);
void destroy_clock(sfClock *clock);
void destroy_planes(plane_t *plane_array);
void destroy_rectangle(sfRectangleShape *rect);
void destroy_sprite(sfSprite *sprite);
void destroy_window(sfRenderWindow *window);
void free_array(char **array);
void display_background(window_t *window, background_t *background);
void display_circle(sfRenderWindow *window, sfCircleShape *circle);
void display_game(my_radar_t *radar);
int display_h_flag(void);
void display_hash_grid(my_radar_t *radar);
void display_planes(my_radar_t *radar);
void display_rectangle(sfRenderWindow *window, sfRectangleShape *rectangle);
void display_sprite(sfRenderWindow *window, sfSprite *sprite);
void display_towers(my_radar_t *radar);
int display_usage(void);
void draw_nb(sfRenderWindow *window, sfText *text, int nb);
void init_csfml(my_radar_t *radar);
int init_hash_grid(my_radar_t *radar);
void init_plane(sfTexture *texture, plane_t *plane, char *line);
void init_tower(sfTexture *texture, tower_t *tower, char *line);
void game_menu(my_radar_t *radar);
void move_plane(my_radar_t *radar);
int count_element(char *path_file, int *nb_plane, int *nb_tower);
int fill_array(char *file_path, my_radar_t *radar);
int read_file(char *file_path, my_radar_t *radar);

#endif /* !FUNC_MY_RADAR_H_ */
