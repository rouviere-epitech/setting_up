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

static char **get_buffer(int fd, int size, char **world)
{
    char *buffer = malloc(sizeof(char) * (size + 1));
    int nb_lines = 1;
    int info[2] = {0, 0};

    read(fd, buffer, size);
    buffer[size] = '\0';
    for (int i = 0; buffer[i]; i++) {
        if (buffer[i] == '\n')
            nb_lines++;
    }
    world = malloc(sizeof(char*) * (nb_lines + 1));
    for (int i = 0; i <= size; i++)
        world = buffer_to_array(buffer, world, i, info);
    world[nb_lines] = NULL;
    free(buffer);
    return world;
}

int get_y(int test, int y, int a)
{
    if (test == 1)
        a = y;
    return a;
}

int get_x(int test, int x, int b)
{
    if (test == 1)
        b = x;
    return b;
}

char replace_a_char(int c, int max, int test)
{
    if (test == 1)
        max = c - 48;
    return max;
}

int replace_or_not(int c, int max)
{
    int test = 0;

    if (c - 48 > max)
        test = 1;
    return test;
}

char **init_map(char *argv, char **map_str)
{
    int fd = 0;
    struct stat sb;

    if (lstat(argv, &sb) == -1) {
        my_putstr("File not found\n");
        return NULL;
    }
    if (S_ISREG(sb.st_mode)) {
        fd = open(argv, O_RDONLY);
        map_str = get_buffer(fd, sb.st_size, map_str);
        close(fd);
        return map_str;
    }
    return NULL;
}
