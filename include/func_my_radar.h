/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** func_my_radar
*/

#ifndef FUNC_MY_RADAR_H_
    #define FUNC_MY_RADAR_H_
    #include "struct.h"

int my_radar(int ac, char **av);
void analyse_events_game(my_radar_t *radar);
void display_background(window_t *window, background_t *background);
void display_game(my_radar_t *radar);
void init_csfml(my_radar_t *radar);
void game_menu(my_radar_t *radar);
int count_element(char *path_file, int *nb_plane, int *nb_tower);
int read_file(char *file_path);

#endif /* !FUNC_MY_RADAR_H_ */
