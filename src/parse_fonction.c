/*
** EPITECH PROJECT, 2026
** G-PSU-200-MAR-2-1-minishell1-16
** File description:
** parse_fonction
*/

#include <unistd.h>
#include <stdlib.h>
#include "../include/my.h"

static int has_slash(char *str)
{
    int i = 0;

    while (str[i]) {
        if (str[i] == '/')
            return 1;
        i++;
    }
    return 0;
}

static int try_exec_paths(char **paths, char **argv, char **env)
{
    char full_path[1024];
    int i = 0;

    while (paths[i]) {
        full_path[0] = '\0';
        my_strcat(full_path, paths[i]);
        my_strcat(full_path, "/");
        my_strcat(full_path, argv[0]);
        if (access(full_path, X_OK) == 0) {
            execve(full_path, argv, env);
            return 1;
        }
        i++;
    }
    return 0;
}

char *get_path(char **env)
{
    int i = 0;

    while (env[i]) {
        if (my_strncmp(env[i], "PATH=", 5) == 0)
            return env[i] + 5;
        i++;
    }
    return NULL;
}

int command_exists(char **argv, char **env)
{
    char *path = get_path(env);
    char **paths;

    if (has_slash(argv[0])) {
        if (access(argv[0], X_OK) == 0) {
            execve(argv[0], argv, env);
            return 1;
        }
        return 0;
    }
    paths = path_to_array(path);
    if (!paths)
        return 0;
    return try_exec_paths(paths, argv, env);
}
