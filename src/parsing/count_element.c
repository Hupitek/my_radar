/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** count_element
*/

#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <stdio.h>
#include "macro.h"
#include "return_macro.h"
#include "struct.h"
#include "../../lib/my/include/my.h"
#include "func_my_radar.h"

static
int check_plane_line(char **args)
{
    if (my_array_len(args) != 7)
        return ERROR_EXIT;
    for (int i = 1; args[i] != NULL; i++) {
        if (my_string_isnum(args[i]) == 0)
            return ERROR_EXIT;
    }
    return SUCCESS_EXIT;
}

static
int check_tower_line(char **args)
{
    if (my_array_len(args) != 4)
        return ERROR_EXIT;
    for (int i = 1; args[i] != NULL; i++) {
        if (my_string_isnum(args[i]) == 0)
            return ERROR_EXIT;
    }
    return SUCCESS_EXIT;
}

static
int check_line(char *line, int *nb_plane, int *nb_tower)
{
    char **arg = my_str_to_word_array(line);

    if (my_strlen(arg[0]) == 1 && arg[0][0] == 'A') {
        if (check_plane_line(arg) == ERROR_EXIT)
            return ERROR_EXIT;
        *nb_plane += 1;
    }
    if (my_strlen(arg[0]) == 1 && arg[0][0] == 'T') {
        if (check_tower_line(arg) == ERROR_EXIT)
            return ERROR_EXIT;
        *nb_tower += 1;
    }
    if (line[0] != 'A' && line[0] != 'T') {
        free(arg);
        return ERROR_EXIT;
    }
    free_array(arg);
    return SUCCESS_EXIT;
}

int count_element(char *path_file, int *nb_plane, int *nb_tower)
{
    FILE *file = fopen(path_file, "r");
    char *line = NULL;
    size_t size = 0;

    if (!file) {
        display_usage();
        return ERROR_EXIT;
    }
    while (getline(&line, &size, file) != -1) {
        if (check_line(line, nb_plane, nb_tower) == ERROR_EXIT) {
            free(line);
            return ERROR_EXIT;
        }
    }
    if (line != NULL)
        free(line);
    fclose(file);
    return SUCCESS_EXIT;
}
