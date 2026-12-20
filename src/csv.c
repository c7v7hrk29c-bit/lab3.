#include "csv.h"
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <math.h>

int read_line(FILE *input_stream, char **line)
{
    size_t used = 0, capacity = 128;
    char *text = (char *)malloc(capacity * sizeof *text);
    *line = NULL;
    if (!text) {
        fprintf(stderr, "Нет памяти для строки.\n");
        return 1;
    }
    int character;
    while ((character = fgetc(input_stream)) != EOF && character != '\n') {
        if (character == 0) {
            free(text);
            fprintf(stderr, "Нулевой байт внутри строки.\n");
            return 1;
        }
        if (used == capacity - 1) {
            char *resized_buffer = capacity <= SIZE_MAX / 2 ? (char *)realloc(text, capacity * 2 * sizeof *text) : NULL;
            if (!resized_buffer) {
                free(text);
                fprintf(stderr, "Не удалось увеличить буфер.\n");
                return 1;
            }
            text = resized_buffer;
            capacity *= 2;
        }
        text[used++] = (char)character;
    }
    if (ferror(input_stream)) {
        free(text);
        fprintf(stderr, "Ошибка чтения потока.\n");
        return 1;
    }
    if (character == EOF && !used) {
        free(text);
        return 0;
    }
    if (used && text[used - 1] == '\r')
        --used;
    text[used] = '\0';
    *line = text;
    return 0;
}

static bool split(char *text, char **fields)
{
    for (int field_index = 0; field_index < 9; ++field_index) {
        char *destination = text;
        fields[field_index] = destination;
        if (*text == '"') {
            ++text;
            while (*text && (*text != '"' || text[1] == '"')) {
                if (*text == '"')
                    ++text;
                *destination++ = *text++;
            }
            if (*text != '"')
                return false;
            ++text;
        } else {
            while (*text && *text != ',') {
                if (*text == '"')
                    return false;
                *destination++ = *text++;
            }
        }
        if (destination == fields[field_index] || *text != (field_index == 8 ? '\0' : ','))
            return false;
        ++text;
        *destination = '\0';
    }
    return true;
}

static bool positive(char *text, int *result)
{
    char *end_pointer;
    errno = 0;
    long parsed_number = strtol(text, &end_pointer, 10);
    if (*text < '0' || *text > '9' || errno || *end_pointer || parsed_number < 1 || parsed_number > INT_MAX)
        return false;
    *result = (int)parsed_number;
    return true;
}

static bool logical(char *text, bool *result)
{
    if (!strcmp(text, "1") || !strcmp(text, "YES"))
        *result = true;
    else if (!strcmp(text, "0") || !strcmp(text, "NO"))
        *result = false;
    else
        return false;
    return true;
}

static bool parse_house(char *text, House *house)
{
    char *fields[9];
    if (!split(text, fields) || strlen(fields[0]) >= sizeof house->developer ||
        strlen(fields[1]) >= sizeof house->district ||
        strpbrk(fields[0], "\t\r") || strpbrk(fields[1], "\t\r"))
        return false;
    strcpy(house->developer, fields[0]);
    strcpy(house->district, fields[1]);
    if (!strcmp(fields[2], material_name(PANEL)))
        house->material = PANEL;
    else if (!strcmp(fields[2], material_name(BRICK)))
        house->material = BRICK;
    else if (!strcmp(fields[2], material_name(MONOLITH)))
        house->material = MONOLITH;
    else
        return false;
    if (strlen(fields[3]) != 4 || !positive(fields[3], &house->year) || house->year < 1000 ||
        !logical(fields[4], &house->lift) || !logical(fields[5], &house->chute) ||
        !positive(fields[6], &house->flats) || !positive(fields[7], &house->floors))
        return false;
    char *end_pointer;
    errno = 0;
    house->area = strtod(fields[8], &end_pointer);
    return !errno && !*end_pointer && isfinite(house->area) && house->area > 0 &&
           strspn(fields[8], "0123456789.eE+-") == strlen(fields[8]);
}

int read_csv(FILE *input_stream, Container *list)
{
    for (size_t row = 1; ; ++row) {
        char *line;
        if (read_line(input_stream, &line))
            return 1;
        if (!line)
            return 0;
        House house = {0};
        bool valid = parse_house(line, &house);
        free(line);
        if (!valid) {
            fprintf(stderr, "Ошибка CSV в строке %zu. Проверьте девять полей.\n", row);
            return 1;
        }
        if (push_back(list, house))
            return 1;
    }
}

static bool put_field(FILE *output_stream, char *text)
{
    if (!strpbrk(text, ",\""))
        return fputs(text, output_stream) >= 0;
    if (fputc('"', output_stream) == EOF)
        return false;
    while (*text) {
        if (*text == '"' && fputc('"', output_stream) == EOF)
            return false;
        if (fputc(*text++, output_stream) == EOF)
            return false;
    }
    return fputc('"', output_stream) != EOF;
}

int write_csv(FILE *output_stream, House *house)
{
    char area[64];
    int digits = snprintf(area, sizeof area, "%.2f", house->area);
    if (digits < 0 || (size_t)digits >= sizeof area || strtod(area, NULL) != house->area)
        snprintf(area, sizeof area, "%.17g", house->area);
    if (!put_field(output_stream, house->developer) || fputc(',', output_stream) == EOF ||
        !put_field(output_stream, house->district) ||
        fprintf(output_stream, ",%s,%d,%d,%d,%d,%d,", material_name(house->material),
                house->year, house->lift, house->chute, house->flats, house->floors) < 0 ||
        fprintf(output_stream, "%s\n", area) < 0) {
        fprintf(stderr, "Ошибка записи CSV.\n");
        return 1;
    }
    return 0;
}
