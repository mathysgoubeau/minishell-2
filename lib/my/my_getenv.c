/*
** EPITECH PROJECT, 2026
** G-PSU-200-MAR-2-1-minishell1-16
** File description:
** my_getenv
*/

#include "../../include/my.h"
#include <stdlib.h>

char *my_getenv(char **env, const char *name)
{
    int i = 0;
    int j;

    if (!env || !name)
        return NULL;
    while (env[i]) {
        j = 0;
        while (env[i][j] && name[j] && env[i][j] == name[j])
            j++;
        if (name[j] == '\0' && env[i][j] == '=')
            return &env[i][j + 1];
        i++;
    }
    return NULL;
}
