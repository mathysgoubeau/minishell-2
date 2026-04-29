/*
** EPITECH PROJECT, 2026
** G-PSU-200-MAR-2-1-minishell2-4
** File description:
** semicolon
*/

#include <stdlib.h>
#include "../include/my.h"

static int is_space(char c)
{
    return (c == ' ' || c == '\t');
}

static void trim_spaces(char *command)
{
    int start = 0;
    int end = my_strlen(command) - 1;
    int i = 0;

    while (command[start] && is_space(command[start]))
        start++;
    while (end >= start && is_space(command[end]))
        end--;
    while (start <= end) {
        command[i] = command[start];
        i++;
        start++;
    }
    command[i] = '\0';
}

static char *get_command(char *line, int start, int end)
{
    int i = 0;
    char *command = malloc(sizeof(char) * (end - start + 1));

    if (!command)
        return NULL;
    while (start < end) {
        command[i] = line[start];
        i++;
        start++;
    }
    command[i] = '\0';
    return command;
}

static int run_command_part(char *line, int start, int end, char **env)
{
    char *command = get_command(line, start, end);

    if (!command)
        return 1;
    trim_spaces(command);
    if (command[0] != '\0')
        execute_pipe_commands(command, env);
    free(command);
    return 0;
}

static int handle_separator(char *line, int *start, int i, char **env)
{
    if (run_command_part(line, *start, i, env) == 1)
        return 1;
    if (line[i] == '\0')
        return 1;
    *start = i + 1;
    return 0;
}

void execute_semicolon_commands(char *line, char **env)
{
    int start = 0;
    int i = 0;

    while (1) {
        if (line[i] != ';' && line[i] != '\0') {
            i++;
            continue;
        }
        if (handle_separator(line, &start, i, env) == 1)
            return;
        i++;
    }
}
