/*
** EPITECH PROJECT, 2026
** my_radar
** File description:
** display_h_flag
*/

#include <fcntl.h>
#include <unistd.h>
#include "macro.h"
#include "return_macro.h"
#include "../../lib/my/include/my.h"

static
char *my_memset(char *buff)
{
    for (int i = 0; i < 33; i++)
        buff[i] = 0;
    return buff;
}

int display_h_flag(void)
{
    char buff[33] = {0};
    int fd = 0;
    int size = 0;

    fd = open(H_FLAG_PATH, O_RDONLY);
    if (fd == -1)
        return ERROR_EXIT;
    size = read(fd, buff, 32);
    while (size > 0) {
        my_putstr(buff);
        my_memset(buff);
        size = read(fd, buff, 32);
    }
    close(fd);
    return SUCCESS_EXIT;
}
