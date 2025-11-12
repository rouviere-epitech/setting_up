/*
** EPITECH PROJECT, 2025
** int my_put_str
** File description:
** task07 of Day03
*/
#include "my.h"
#include <stdio.h>
#include <stdlib.h>

char *my_int_to_str(int n, char *str2, int *i)
{
    if (n < 0){
        str2[(*i)] = '-';
        *i = *i + 1;
        n = -n;
    }
    if (n >= 10){
        my_int_to_str(n / 10, str2, i);
    }
    str2[(*i)] = ((n % 10) + '0');
    *i = *i + 1;
    return str2;
}
