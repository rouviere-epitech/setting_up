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

char del_first_line(int del, char *buffer)
{
    for (int i = 0; buffer[i] != '\n'; i++)
        del++;
    del++;
    return del;
}

char **final_fill(char **map_str, int a, int b, int max)
{
    int test = a;

    for (int cote = max; cote > 0; cote--) {
        a = test;
        for (int temp = max; temp > 0; a--) {
            map_str[a][b] = 'x';
            temp--;
        }
        b--;
    }
    return map_str;
}

char **fill_correct_map(int **map_int, char **map_str)
{
    int height = 0;
    int length;
    int max = 0;
    int a = 0;
    int b = 0;
    int test;

    while (map_str[height] != NULL)
        height++;
    length = my_strlen(map_str[0]);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < length; x++) {
            test = replace_or_not(map_int[y][x], max);
            max = replace_a_char(map_int[y][x], max, test);
            b = get_x(test, x, b);
            a = get_y(test, y, a);
        }
    }
    return final_fill(map_str, a, b, max);
}

int check_replace(int **map_int, int y, int x)
{
    if (map_int[y - 1][x] == '0')
        return 1;
    if (map_int[y - 1][x - 1] == '0')
        return 1;
    if (map_int[y][x - 1] == '0')
        return 1;
    if (map_int[y][x] == '0')
        return 1;
    return 0;
}

int **check_around(int **map_int, char **map_str, int y, int x)
{
    int height = 0;
    int length = my_strlen(map_str[0]);
    int min = 2147483646;

    while (map_str[height] != NULL)
        height++;
    if (y > height || x > length)
        return map_int;
    if (map_int[y][x - 1] <= min && map_int[y][x - 1] != '0')
        min = map_int[y][x - 1];
    if (map_int[y - 1][x - 1] <= min && map_int[y - 1][x - 1] != '0')
        min = map_int[y - 1][x - 1];
    if (map_int[y - 1][x] <= min && map_int[y - 1][x] != '0')
        min = map_int[y - 1][x];
    if (check_replace(map_int, y, x) == 1)
        return map_int;
    map_int[y][x] = (min + 1);
    return map_int;
}
