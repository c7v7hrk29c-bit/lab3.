#include "header.h"
#include <stdlib.h>
#include <time.h>

static int load(Options *options, Container *list)
{
    char *file_path = options->input;
    if (options->mode == PRINT && !options->input) {
        if (read_line(stdin, &file_path))
            return 1;
        if (!file_path || !*file_path) {
            free(file_path);
            fprintf(stderr, "Не введено имя файла.\n");
            return 1;
        }
    }
    FILE *input_stream = file_path ? fopen(file_path, "r") : stdin;
    if (!input_stream) {
        fprintf(stderr, "Не удалось открыть файл %s для чтения.\n", file_path);
        if (!options->input)
            free(file_path);
        return 1;
    }
    if (!options->input) {
        free(file_path);
        file_path = NULL;
    }
    int error = read_csv(input_stream, list);
    if (input_stream != stdin && fclose(input_stream)) {
        fprintf(stderr, "Ошибка закрытия входного файла.\n");
        return 1;
    }
    if (error)
        return 1;
    return 0;
}

int main(int argument_count, char **argument_values)
{
    Options options;
    if (parse_arguments(argument_count, argument_values, &options))
        return 1;

    Container list;
    init(&list);
    if (options.mode != GENERATE && load(&options, &list)) {
        list.methods.clear(&list);
        return 1;
    }

    FILE *output_stream = options.output ? fopen(options.output, "w") : stdout;
    if (!output_stream) {
        fprintf(stderr, "Не удалось открыть файл %s для записи.\n", options.output);
        list.methods.clear(&list);
        return 1;
    }

    int error = 0;
    switch (options.mode) {
    case GENERATE:
        srand((unsigned)time(NULL));
        error = generate_data(output_stream, options.number);
        break;
    case SORT:
        error = sort_data(output_stream, &list, &options);
        break;
    case PRINT:
        error = print_table(output_stream, &list);
        break;
    default:
        fprintf(stderr, "Неизвестный режим.\n");
        error = 1;
    }

    list.methods.clear(&list);
    if ((output_stream == stdout ? fflush(output_stream) : fclose(output_stream)) != 0) {
        fprintf(stderr, "Не удалось завершить запись.\n");
        return 1;
    }
    if (error)
        return 1;
    return 0;
}
