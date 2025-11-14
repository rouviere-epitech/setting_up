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

static int **find_all_square(int **map_int, char **map_str)
{
    int height = 0;
    int length = my_strlen(map_str[0]);

    while (map_str[height] != NULL)
        height++;
    for (int y = 1; y < height; y++) {
        for (int x = 1; x < length; x++) {
            map_int = check_around(map_int, map_str, y, x);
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
    int length = 0;
    int total = 0;
    int *arr = NULL;

    while (map_str[height] != NULL)
        height++;
    length = my_strlen(map_str[0]);
    total = height * length;
    map_int = malloc(sizeof(int*) * height);
    arr = malloc(total * sizeof(int));
    for (int i = 0; i < height; i++)
        for (int j = 0; j < length; j++)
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
            my_put_nbr(map_int[y][x] - 48, 0);
        my_putchar('\n');
    }
}

static void print_result2(char **map_str)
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

static int print_result3(char **map_str, int **map_int)
{
    int length = my_strlen(map_str[0]);

    for (int i = 0; map_str[i] != NULL; i++) {
        if (write(1, map_str[i], length + 1) != length + 1) {
            free_all(map_str, map_int);
            return 1;
        }
        if (my_putchar('\n') != 1) {
            free_all(map_str, map_int);
            return 1;
        }
    }
    return 0;
}

static int except(char *buffer, int size, int fd)
{
    int del = del_first_line(del, buffer);

    for (int i = del; i <= size - 1; i++) {
        if (buffer[i] != '\n' && buffer[i] != '.')
            return 0;
    }
    for (int i = del; i <= size - 1; i++) {
        if (buffer[i] == '.')
            my_putchar('x');
        else
            my_putchar(buffer[i]);
    }
    my_putchar('\n');
    buffer[size] = '\0';
    close(fd);
    return 1;
}

static int check_error(char *argv)
{
    int fd = 0;
    struct stat sb;
    char *buffer = NULL;
    int size = 0;
    int res = 0;

    if (lstat(argv, &sb) == -1)
        return 1;
    if (S_ISREG(sb.st_mode)) {
        buffer = malloc(sizeof(char) * (sb.st_size));
        fd = open(argv, O_RDONLY);
        size = sb.st_size - 1;
        if (size < 3)
            return 1;
        read(fd, buffer, size);
        if (except(buffer, size, fd) == 1)
            return 2;
        return temp(buffer, size);
    }
    return 1;
}

int main(int argc, char *argv[])
{
    char **map_str = NULL;
    int **map_int = NULL;

    if (check_error(argv[1]) == 2)
        return 0;
    if (check_error(argv[1]) == 1)
        return 84;
    if (argc != 2)
        return 84;
    map_str = init_map(argv[1], map_str);
    if (map_str == NULL)
        return 84;
    map_int = map_to_int_array(map_str, map_int);
    if (map_int == NULL)
        return 84;
    map_int = find_all_square(map_int, map_str);
    fill_correct_map(map_int, map_str);
    if (print_result3(map_str, map_int) != 0)
        return 84;
    return 0;
}
