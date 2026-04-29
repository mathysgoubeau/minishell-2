/*
** EPITECH PROJECT, 2026
** G-PSU-200-MAR-2-1-minishell1-16
** File description:
** my_strdup
*/

#include "../../include/my.h"
#include <stdlib.h>

char *my_strdup(char *str)
{
    int i = 0;
    char *dup;

    while (str[i])
        i++;
    dup = malloc(sizeof(char) * (i + 1));
    if (!dup)
        return NULL;
    i = 0;
    while (str[i]) {
        dup[i] = str[i];
        i++;
    }
    dup[i] = '\0';
    return dup;
}
