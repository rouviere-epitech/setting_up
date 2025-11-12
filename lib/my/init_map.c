/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include "my.h"
#include <unistd.h>

static char **buffer_to_array(char *buffer, char **world, int i, int *info)
{
    int line_length = 0;

    if (buffer[i] == '\n' || buffer[i] == '\0') {
        line_length = i - info[1];
        world[info[0]] = malloc(sizeof(char) * (line_length + 1));
        if (!world[info[0]])
            return NULL;
        for (int j = 0; j < line_length; j++) {
            world[info[0]][j] = buffer[info[1] + j];
        }
        world[info[0]][line_length] = '\0';
        info[0] += 1;
        info[1] = i + 1;
    }
    return world;
}

char **get_buffer(int fd, int size, char **world)
{
    char *buffer = malloc(sizeof(char) * (size + 1));
    int nb_lines = 1;
    int info[2] = {0, 0};

    read(fd, buffer, size);
    buffer[size] = '\0';
    for (int i = 0; buffer[i]; i++)
        if (buffer[i] == '\n')
            nb_lines++;
    world = malloc(sizeof(char*) * (nb_lines + 1));
    for (int i = 0; i <= size; i++)
        world = buffer_to_array(buffer, world, i, info);
    world[nb_lines] = NULL;
    free(buffer);
    return world;
}

char **init_map(char *argv, char **map_str)
{
    int fd = open(argv, O_RDONLY);
    struct stat sb;

    if (lstat(argv, &sb) == -1) {
        my_putstr("File not found\n");
        return NULL;
    }
    map_str = get_buffer(fd, sb.st_size, map_str);
    close(fd);
    return map_str;
}
