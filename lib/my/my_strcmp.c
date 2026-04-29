/*
** EPITECH PROJECT, 2026
** G-PSU-200-MAR-2-1-minishell1-16
** File description:
** my_strcmp
*/

#include "../../include/my.h"

int my_strcmp(const char *s1, const char *s2)
{
    int i = 0;

    while (s1[i] && s2[i] && s1[i] == s2[i])
        i++;
    return (unsigned char)s1[i] - (unsigned char)s2[i];
}
