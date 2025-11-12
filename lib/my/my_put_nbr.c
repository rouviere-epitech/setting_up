/*
** EPITECH PROJECT, 2025
** int my_put_str
** File description:
** task07 of Day03
*/
#include "my.h"
#include <stdio.h>
#include <stdarg.h>

int my_put_nbr(int nb, int count)
{
    long n = nb;

    if (n < 0){
        my_putchar('-');
        n = -n;
        count += 1;
    }
    if (n >= 10){
        count = my_put_nbr(n / 10, count);
    }
    my_putchar((n % 10) + '0');
    count += 1;
    return count;
}
