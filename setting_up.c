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

static char **fill_correct_map(int **map_int, char **map_str)
{
    int height = 0;
    int length = my_strlen(map_str[0]);
    int max = 0;
    int a = 0;
    int b = 0;
    int cote = 0;
    int temp = 0;

    while (map_str[height] != NULL)
        height++;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < length; x++) {
            if (map_int[y][x] - 48 > max) {
                max = map_int[y][x] - 48;
                a = y;
                b = x;
            }
        }
    }
    cote = a;
    temp = a;
    for (; cote != 0 ; cote--) {
        a = temp;
        while (a != 0) {
            map_str[a][b] = 'X';
            // printf("%d %d \n", a, b);
            a --;
        }
        // printf("test %d %d %d\n", a, b, cote);
        b--;
    }
    // my_putchar('\n');
    // my_put_nbr(a, 0);
    // my_putchar('\n');
    // my_put_nbr(b, 0);
    // my_putchar('\n');
    return map_str;
}

static int **check_around(int **map_int, char **map_str, int y, int x)
{
    int height = 0;
    int length = my_strlen(map_str[0]);
    int min = 1000;

    // printf("coord %d %d %d \n", map_int[y][x-1] - 48, y, x);
    while (map_str[height] != NULL)
        height++;
    if (y > height || x > length)
                return map_int;
    if (map_int[y][x-1] - 48 <= min && map_int[y][x-1] != '0')
        min = map_int[y][x-1] - 48;
    if (map_int[y-1][x-1] - 48 <= min && map_int[y-1][x-1] != '0')
        min = map_int[y-1][x-1] - 48;
    if (map_int[y-1][x] - 48 <= min && map_int[y-1][x] != '0')
        min = map_int[y-1][x] - 48;
    if (map_int[y-1][x] == '0' || map_int[y-1][x-1] == '0' || map_int[y][x-1] == '0' || map_int[y][x] == '0')
        return map_int;
    map_int[y][x] = (min + 1) +'0';
    // printf("%d %d %d \n", map_int[y][x-1] - 48, map_int[y-1][x] - 48, map_int[y-1][x-1] - 48);
    return map_int;
}

static int **find_all_square(int **map_int, char **map_str)
{
    int height = 0;
    int length = my_strlen(map_str[0]);

    while (map_str[height] != NULL)
        height++;
    for (int y = 1; y < height; y++) {
        for(int x = 1; x < length; x++) {
            map_int = check_around(map_int, map_str,y, x);
        }
    }
    return map_int;
}

static int str_bin(char map_str, int map_int)
{
    if (map_str == '.') {
        map_int = '1';
    } else
        map_int = '0';
    return map_int;
}

static int **map_to_int_array(char **map_str, int **map_int)
{
    int height = 0;
    int length = my_strlen(map_str[1]);
    int total;
    int *arr;

    while (map_str[height] != NULL)
        height++;
    total = height * length;
    map_int = malloc(sizeof(int*) * height);
    arr = malloc(total * sizeof(int));
    for (int i = 0; map_str[i] != 0; i++)
        for (int j = 0; map_str[i][j] != 0; j++)
            arr[j + i * length] = str_bin(map_str[i][j], arr[j + i * length]);
    for (int a = 0; a < height; a++)
        map_int[a] = arr + length * a; 
    return map_int;
}

static void print_result(int **map_int, char **map_str)
{
    int height = 0;
    int length = my_strlen(map_str[0]);

    while (map_str[height] != NULL)
        height++;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < length; x++)
            my_putchar(map_int[y][x]);
        my_putchar('\n');
    }
}

static void print_result2(int **map_int, char **map_str)
{
    int height = 0;
    int length = my_strlen(map_str[0]);

    while (map_str[height] != NULL)
        height++;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < length; x++)
            my_putchar(map_str[y][x]);
        my_putchar('\n');
    }
}

static void free_all(char **map_str, int **map_int)
{
    for (int i = 0; map_str[i] != NULL; i++)
        free(map_str[i]);
    free(map_str);
    free(map_int[0]);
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
    // print_result2(map_int, map_str);
    // print_result(map_int, map_str);
    // my_putchar('\n');
    map_int = find_all_square(map_int, map_str);
    // print_result(map_int, map_str);
    // my_putchar('\n');
    fill_correct_map(map_int, map_str);
    print_result2(map_int, map_str);
    free_all(map_str, map_int);
    return 0;
}
