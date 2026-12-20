#include "command-line_arguments.h"
#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

static int parse_count(char *text, size_t *number)
{
    char *end_pointer;
    errno = 0;
    uintmax_t value = strtoumax(text, &end_pointer, 10);
    if (*text < '0' || *text > '9' || *end_pointer || errno || value > SIZE_MAX || !value) {
        fprintf(stderr, "Количество домов должно быть положительным целым числом.\n");
        return 1;
    }
    *number = (size_t)value;
    return 0;
}

int parse_arguments(int argument_count, char **argument_values, Options *options)
{
    *options = (Options){0};
    char *type = NULL, *algorithm = NULL, *key = NULL;
    for (int argument_index = 1; argument_index < argument_count; ++argument_index) {
        char *argument = argument_values[argument_index];
        Mode mode = NONE;
        if (!strcmp(argument, "-s") || !strcmp(argument, "--sort"))
            mode = SORT;
        else if (!strcmp(argument, "-P") || !strcmp(argument, "--print") || !strcmp(argument, "-print"))
            mode = PRINT;
        else if (!strcmp(argument, "-g") || !strcmp(argument, "--generate") ||
                 !strncmp(argument, "--generate=", 11))
            mode = GENERATE;
        if (mode != NONE) {
            if (options->mode != NONE) {
                fprintf(stderr, "Укажите только один режим.\n");
                return 1;
            }
            options->mode = mode;
            if (mode == GENERATE) {
                char *text = strchr(argument, '=');
                if (text)
                    ++text;
                else if (argument_index + 1 < argument_count)
                    text = argument_values[++argument_index];
                else {
                    fprintf(stderr, "Пропущено количество домов.\n");
                    return 1;
                }
                if (parse_count(text, &options->number))
                    return 1;
            }
            continue;
        }

        char *long_names[] = {"--in", "--out", "--type", "--algorithm", "--key"};
        char *short_names[] = {"-i", "-o", "-t", "-a", "-k"};
        char **destinations[] = {&options->input, &options->output, &type, &algorithm, &key};
        size_t option_index = 0, option_count = sizeof long_names / sizeof *long_names;
        char *value = NULL;
        for (; option_index < option_count; ++option_index) {
            size_t name_length = strlen(long_names[option_index]);
            if (!strncmp(argument, long_names[option_index], name_length) && argument[name_length] == '=') {
                value = argument + name_length + 1;
                break;
            }
            if (!strcmp(argument, long_names[option_index]) || !strcmp(argument, short_names[option_index])) {
                if (argument_index + 1 < argument_count && argument_values[argument_index + 1][0] != '-')
                    value = argument_values[++argument_index];
                break;
            }
        }
        if (option_index == option_count || !value || !*value || *destinations[option_index]) {
            fprintf(stderr, "Неизвестный, повторный или неполный параметр %s.\n", argument);
            return 1;
        }
        *destinations[option_index] = value;
    }
    if (options->mode == NONE || (options->mode == GENERATE && options->input) ||
        (options->mode != SORT && (type || algorithm || key))) {
        fprintf(stderr, "Проверьте режим (-g N, -s, -P) и его параметры.\n");
        return 1;
    }
    if (type) {
        if (!strcmp(type, "D") || !strcmp(type, "desc"))
            options->descending = true;
        else if (strcmp(type, "A") && strcmp(type, "asc")) {
            fprintf(stderr, "Допустимый порядок — asc или desc.\n");
            return 1;
        }
    }
    if (algorithm) {
        if (!strcmp(algorithm, "patience"))
            options->patience = true;
        else if (strcmp(algorithm, "shell")) {
            fprintf(stderr, "Допустимый алгоритм — shell или patience.\n");
            return 1;
        }
    }
    options->compare = choose_compare(key ? key : "year");
    if (!options->compare) {
        fprintf(stderr, "Неизвестное поле сортировки.\n");
        return 1;
    }
    return 0;
}
