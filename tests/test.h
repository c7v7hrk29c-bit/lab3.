#pragma once
#include "header.h"
#include <stdlib.h>
#include <string.h>

#define CHECK(test) do { \
    if (!(test)) { \
        fprintf(stderr, "Тест не пройден, строка %d: %s\n", __LINE__, #test); \
        return 1; \
    } \
} while (0)
