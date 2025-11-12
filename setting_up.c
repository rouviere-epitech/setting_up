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
#include "include/my.h"
#include <unistd.h>

static int **str_to_bin(char **map_str, int **map_int, int x, int y)
{
    int height = 0;
    int length = my_strlen(map_str[0]) + 1;

    while (map_str[height] != NULL)
        height++;
    if (x < 0 || y < 0 || y > height || x > length)
        return map_int;
    if (map_str[x][y] == '.') {
        map_int[x][y] = '1';
    } else
        map_int[x][y] = '0';
    return map_int;
}

static int **array_str_to_int(char **map_str, int **map_int)
{
    int length = my_strlen(map_str[0]) + 1;

    for (int x = 0; map_str[x] != NULL; x++) {
        for (int y = 0; y != length; y++) {
            map_int = str_to_bin(map_str, map_int, x, y);
        }
    }
    return map_int;
}

static int **map_to_int_array(char **map_str, int **map_int)
{
    int height = 0;
    int length = my_strlen(map_str[0]);

    while (map_str[height] != NULL)
        height++;
    map_int = malloc(sizeof(char*) * height);
    for (int i = 0; i < height; i++) {
        map_int[i] = malloc(sizeof(char) * length);
    }
    map_int = array_str_to_int(map_str, map_int);
    return map_int;
}

static void print_result(int **map_int, char **map_str)
{
    int height = 0;
    int length = my_strlen(map_str[0]);

    while (map_str[height] != NULL)
        height++;
    for (int y = 0; y != height; y++) {
        for (int x = 0; x != length; x++)
            my_putchar(map_int[y][x]);
        my_putchar('\n');
    }
}

static void free_all(char **map_str, int **map_int)
{
    for (int i = 0; map_str[i] != NULL; i++)
        free(map_str[i]);
    free(map_str);
    for (int i = 0; map_int[i] != NULL; i++)
        free(map_int[i]);
    free(map_int);
}

int main(int argc, char *argv[])
{
    char **map_str = init_map(argv[1], map_str);
    int **map_int = NULL;

    if (map_str == NULL)
        return 84;
    map_int = map_to_int_array(map_str, map_int);
    if (map_int == NULL)
        return 84;
    // print_result(map_int, map_str);
    free_all(map_str, map_int);
    return 0;
}
