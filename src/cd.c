/*
** EPITECH PROJECT, 2026
** G-PSU-200-MAR-2-1-minishell1-16
** File description:
** cd
*/

#include "../include/my.h"
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

static int print_cd_error(char *message)
{
    write(2, message, my_strlen(message));
    return 84;
}

int my_cd(char **args, char **env)
{
    char *home;

    if (args[1] && args[2])
        return print_cd_error("cd: Too many arguments.\n");
    if (args[1] == NULL) {
        home = my_getenv(env, "HOME");
        if (chdir(home) == -1) {
            perror("cd");
            return 84;
        }
        return 0;
    }
    if (chdir(args[1]) == -1) {
        perror("cd");
        return 84;
    }
    return 0;
}
