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

char **get_buffer(int fd, int size, char **world)
{
    char *buffer = malloc(sizeof(char) * (size + 1));
    int nb_lines = 1;
    int length = 0;
    char *temp = NULL;
    int pos = 0;
    int total = 0;

    read(fd, buffer, size);
    buffer[size] = '\0';
    for (int i = 0; buffer[i]; i++)
        if (buffer[i] == '\n')
            nb_lines++;
    for (int a = 0; buffer[a] != '\n'; a++)
        length++;
    length++;
    total = nb_lines * length;
    printf("%d %d %d \n", length, nb_lines, total);
    world = malloc((nb_lines) * sizeof(char*));
    temp = malloc((total) * sizeof(char));
    for (int j = 0; pos < total-1; j++) {
        if (buffer[j] != '\n' || buffer[j] != '\0') {
            temp[pos] = buffer[j];
            pos++;
        }
    }
    for (int a = 0; a < nb_lines; a++) {
        if (length * a < length)
            world[a] = temp + length * a; 
    }
    for (int a = 0; world[a] != NULL; a++) {
        printf("%s \n", world[a]);
    }
    free(buffer);
    return world;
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
