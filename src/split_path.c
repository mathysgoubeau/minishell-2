/*
** EPITECH PROJECT, 2026
** G-PSU-200-MAR-2-1-minishell1-16
** File description:
** split_path
*/

#include <stdlib.h>
#include "../include/my.h"

char **path_to_array(char *path)
{
    char *copy;
    int i = 0;

    if (!path)
        return NULL;
    copy = my_strdup(path);
    if (!copy)
        return NULL;
    while (copy[i]) {
        if (copy[i] == ':')
            copy[i] = ' ';
        i++;
    }
    return my_str_to_word_array(copy);
}
