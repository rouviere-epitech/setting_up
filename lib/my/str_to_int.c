/*
** EPITECH PROJECT, 2025
** int my_put_str
** File description:
** task07 of Day03
*/
#include "my.h"
#include <stdio.h>
#include <stdlib.h>

int str_to_int(char *buffer, int weight)
{
    int puissance = 1;

    for (int a = my_strlen(buffer); a != -1; a--){
        if (buffer[a] - 48 >= 0 && buffer[a] - 48 <= 9) {
            weight = weight + (buffer[a] - 48) * puissance;
            puissance = puissance * 10;
        }
    }
    return weight;
}

int count_height(int weight, int size, char *buffer)
{
    int compteur = 0;

    for (int i = 0; i != size; i++) {
        if (buffer[i] == '\n')
            compteur++;
    }
    if (compteur != weight)
        return 1;
    return 0;
}

static int check_lines(int start, int size, char *buffer)
{
    int compteur = 0;

    for (int i = start; buffer[i] != '\n'; i++)
        compteur++;
    start = start + compteur;
    compteur++;
    while (start < size) {
        if (buffer[start] != '\n')
            return 1;
        start = start + compteur;
    }
    return 0;
}

static void free_it(char *buffer, char *str)
{
    free(buffer);
    free(str);
}

static int check_char(int size, char *buffer)
{
    char *str = malloc((size) * sizeof(char));

    for (int i = 0; i != size; i++) {
        str[i] = '\0';
    }
    for (int i = 0; buffer[i] != '\n'; i++)
        str[i] = buffer[i];
    if (check_lines(my_strlen(str) + 1, size, buffer) == 1) {
        free_it(buffer, str);
        return 1;
    }
    for (int i = my_strlen(str) + 1; i != size; i++) {
        if (buffer[i] != 'o' && buffer[i] != '.' && buffer[i] != '\n') {
            free_it(buffer, str);
            return 1;
        }
    }
    free_it(buffer, str);
    return 0;
}

int temp(char *buffer, int size)
{
    int weight = 0;

    if (buffer[0] == '-') {
        return 1;
    }
    weight = str_to_int(buffer, weight);
    if (count_height(weight, size, buffer) == 1) {
        return 1;
    }
    if (check_char(size, buffer) == 1) {
        return 1;
    }
    return 0;
}
