/*
** EPITECH PROJECT, 2026
** G-PSU-200-MAR-2-1-minishell1-16
** File description:
** my
*/

#ifndef MY_H_
    #define MY_H_

int my_strcmp(const char *s1, const char *s2);
int ls(int ac, char **av, char **env);
int my_strncmp(const char *s1, const char *s2, int n);
int my_strlen(const char *str);
void print_path(char **env);
char *my_strcat(char *dest, char *src);
char **my_str_to_word_array(char *str);
char *my_strdup(char *str);
char **path_to_array(char *path);
int command_exists(char **argv, char **env);
char *my_strdup(char *str);
int my_cd(char **args, char **env);
char *my_getenv(char **env, const char *name);
void execute_simple_command(char *line, char **env);
void execute_semicolon_commands(char *line, char **env);
void execute_pipe_commands(char *line, char **env);
void free_words(char **words);
int run_child(char **argv, char **env);

#endif
