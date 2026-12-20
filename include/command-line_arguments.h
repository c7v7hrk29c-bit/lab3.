#pragma once

#include "comparators.h"
#include <stddef.h>

typedef enum { NONE, GENERATE, SORT, PRINT } Mode;
typedef struct {
    Mode mode;
    char *input, *output;
    size_t number;
    bool descending, patience;
    Comparator compare;
} Options;

int parse_arguments(int argument_count, char **argument_values, Options *options);
