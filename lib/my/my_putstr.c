/*
** EPITECH PROJECT, 2025
** my_putstr.c
** File description:
** task02 of Day04
*/
#include "my.h"

int my_putstr(char const *str)
{
    int count = 0;

    for (int i = 0; str[i] != '\0'; i++){
        count += my_putchar(str[i]);
    }
    return count;
}
