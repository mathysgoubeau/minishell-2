/*
** EPITECH PROJECT, 2026
** G-PSU-200-MAR-2-1-minishell2-4
** File description:
** pipe
*/

#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include "../include/my.h"

static char *copy_part(char *line, int start, int end)
{
    int i = 0;
    char *part = malloc(sizeof(char) * (end - start + 1));

    if (!part)
        return NULL;
    while (start < end) {
        part[i] = line[start];
        i++;
        start++;
    }
    part[i] = '\0';
    return part;
}

static void trim_spaces(char *command)
{
    int start = 0;
    int end = my_strlen(command) - 1;
    int i = 0;

    while (command[start] && (command[start] == ' ' || command[start] == '\t'))
        start++;
    while (end >= start && (command[end] == ' ' || command[end] == '\t'))
        end--;
    while (start <= end) {
        command[i] = command[start];
        i++;
        start++;
    }
    command[i] = '\0';
}

static int store_command(char **commands, char *line, int start, int end)
{
    int i = 0;

    while (commands[i])
        i++;
    commands[i] = copy_part(line, start, end);
    if (!commands[i])
        return 84;
    trim_spaces(commands[i]);
    commands[i + 1] = NULL;
    return 0;
}

static char **split_pipe_commands(char *line)
{
    char **commands = malloc(sizeof(char *) * (my_strlen(line) + 2));
    int start = 0;
    int i = 0;

    if (!commands)
        return NULL;
    commands[0] = NULL;
    while (1) {
        if (line[i] != '|' && line[i] != '\0') {
            i++;
            continue;
        }
        if (store_command(commands, line, start, i) == 84)
            return NULL;
        if (line[i] == '\0')
            break;
        start = i + 1;
        i++;
    }
    return commands;
}

static void free_command_list(char **commands)
{
    int i = 0;

    if (!commands)
        return;
    while (commands[i]) {
        free(commands[i]);
        i++;
    }
    free(commands);
}

static void child_pipe_command(char *command,
    int input_fd, int output_fd, char **env)
{
    char **argv = my_str_to_word_array(command);

    if (!argv || !argv[0]) {
        free_words(argv);
        exit(0);
    }
    if (input_fd != 0) {
        dup2(input_fd, 0);
        close(input_fd);
    }
    if (output_fd != 1) {
        dup2(output_fd, 1);
        close(output_fd);
    }
    if (run_child(argv, env) == 84) {
        free_words(argv);
        exit(84);
    }
    free_words(argv);
    exit(0);
}

static void launch_pipe_child(char *command,
    int input_fd, int output_fd, char **env)
{
    int pid = fork();

    if (pid == 0)
        child_pipe_command(command, input_fd, output_fd, env);
}

static void wait_children(int count)
{
    int status = 0;

    while (count > 0) {
        wait(&status);
        count--;
    }
}

static void execute_pipeline(char **commands, char **env)
{
    int count = 0;
    int fd[2];
    int input_fd = 0;
    int i = 0;

    while (commands[count]) count++;
    while (i < count) {
        if (i != count - 1)
            pipe(fd);
        launch_pipe_child(commands[i], input_fd,
            i == count - 1 ? 1 : fd[1], env);
        if (input_fd != 0)
            close(input_fd);
        if (i != count - 1) {
            close(fd[1]);
            input_fd = fd[0];
        }
        i++;
    }
    wait_children(i);
}

void execute_pipe_commands(char *line, char **env)
{
    char **commands = split_pipe_commands(line);

    if (!commands)
        return;
    if (!commands[1]) {
        execute_simple_command(commands[0], env);
        free_command_list(commands);
        return;
    }
    execute_pipeline(commands, env);
    free_command_list(commands);
}
