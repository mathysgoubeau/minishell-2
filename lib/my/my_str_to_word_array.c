/*
** EPITECH PROJECT, 2026
** G-PSU-200-MAR-2-1-minishell1-16
** File description:
** my_str_to_word_array
*/

#include <stdlib.h>
#include "../../include/my.h"

static int is_sep(char c)
{
    if (c == ' ')
        return 1;
    return 0;
}

static int count_words(char *str)
{
    int i = 0;
    int words = 0;

    while (str[i]) {
        if (!is_sep(str[i]) && (i == 0 || is_sep(str[i - 1])))
            words++;
        i++;
    }
    return words;
}

static int get_word_len(char *str, int start)
{
    int len = 0;

    while (str[start + len] && !is_sep(str[start + len]))
        len++;
    return len;
}

static int add_word(char *str, char **tab, int i, int j)
{
    int len = get_word_len(str, i);
    int l = 0;

    tab[j] = malloc(sizeof(char) * (len + 1));
    while (l < len) {
        tab[j][l] = str[i + l];
        l++;
    }
    tab[j][l] = '\0';
    return len;
}

static int try_add_word(char *str, char **tab, int i, int j)
{
    if (is_sep(str[i]))
        return 0;
    if (i != 0 && !is_sep(str[i - 1]))
        return 0;
    return add_word(str, tab, i, j);
}

static int fill_words(char *str, char **tab)
{
    int i = 0;
    int j = 0;
    int len;

    while (str[i]) {
        len = try_add_word(str, tab, i, j);
        if (len == 0) {
            i++;
            continue;
        }
        i = i + len;
        j++;
    }
    tab[j] = NULL;
    return 0;
}

char **my_str_to_word_array(char *str)
{
    char **tab;

    tab = malloc(sizeof(char *) * (count_words(str) + 1));
    if (fill_words(str, tab) == -1)
        return NULL;
    return tab;
}
