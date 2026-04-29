/*
** EPITECH PROJECT, 2026
** G-PSU-200-MAR-2-1-minishell1-16
** File description:
** mysh
*/

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include "include/my.h"

void free_words(char **words)
{
    int i = 0;

    if (!words)
        return;
    while (words[i]) {
        free(words[i]);
        i++;
    }
    free(words);
}

static void print_command_not_found(char *command)
{
    write(2, command, my_strlen(command));
    write(2, ": Command not found.\n", 21);
}

int run_child(char **argv, char **env)
{
    if (my_strcmp(argv[0], "cd") == 0)
        return my_cd(argv, env);
    if (command_exists(argv, env) == 0) {
        print_command_not_found(argv[0]);
        return 84;
    }
    return 0;
}

static void run_command(char **argv, char **env)
{
    int pid = fork();
    int status = 0;

    if (pid == -1)
        return;
    if (pid == 0) {
        if (run_child(argv, env) == 84)
            exit(84);
        exit(0);
    }
    waitpid(pid, &status, 0);
}

void execute_simple_command(char *line, char **env)
{
    char **argv = my_str_to_word_array(line);

    if (!argv || !argv[0]) {
        free_words(argv);
        return;
    }
    if (my_strcmp(argv[0], "cd") == 0) {
        my_cd(argv, env);
        free_words(argv);
        return;
    }
    run_command(argv, env);
    free_words(argv);
}

int main(int ac, char **av, char **env)
{
    char *line = NULL;
    size_t len = 0;
    int interactive = isatty(0);

    while (1) {
        if (interactive)
            write(1, "Mt2s-MiniShell-> ", 17);
        if (getline(&line, &len, stdin) == -1)
            break;
        if (my_strcmp(line, "exit\n") == 0)
            break;
        if (line[0] != '\0' && line[my_strlen(line) - 1] == '\n')
            line[my_strlen(line) - 1] = '\0';
        execute_semicolon_commands(line, env);
    }
    free(line);
    return 0;
}
