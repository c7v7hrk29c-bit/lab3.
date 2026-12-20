#include "struct_house.h"

char *material_name(Material type)
{
    char *names[] = {"панельный", "кирпичный", "монолитный"};
    return names[type];
}
