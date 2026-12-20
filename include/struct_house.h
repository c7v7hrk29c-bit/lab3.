#pragma once

#include <stdbool.h>

typedef enum { PANEL, BRICK, MONOLITH } Material;

typedef struct {
    char developer[256];
    char district[256];
    Material material;
    int year;
    bool lift;
    bool chute;
    int flats;
    int floors;
    double area;
} House;

char *material_name(Material type);
