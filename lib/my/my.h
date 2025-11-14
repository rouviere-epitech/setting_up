/*
** EPITECH PROJECT, 2025
** my_power_it.c
** File description:
** task06 of day05
*/

#ifndef MY
    #define MY
int my_putchar(char c);
int my_put_nbr(int nb, int count);
int my_putstr(char const *str);
char *my_revstr(char *str);
int my_strlen(char const *str);
char *my_int_to_str(int n, char *str2, int *i);
char **init_map(char *argv, char **world);
int get_y(int test, int y, int a);
int get_x(int test, int x, int b);
char replace_a_char(int c, int max, int test);
int replace_or_not(int c, int max);
char **final_fill(char **map_str, int a, int b, int max);
char **fill_correct_map(int **map_int, char **map_str);
int check_replace(int **map_int, int y, int x);
int **check_around(int **map_int, char **map_str, int y, int x);
static int get_weight(char *str, int weight);
int count_height(int weight, int size, char *buffer);
int temp(char *buffer, int size);
int str_to_int(char *buffer, int weight);
#endif /* MY */
