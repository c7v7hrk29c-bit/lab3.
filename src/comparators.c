#include "comparators.h"
#include <string.h>

static int developer(House *first_house, House *second_house)
{
    return strcmp(first_house->developer, second_house->developer);
}

static int district(House *first_house, House *second_house)
{
    return strcmp(first_house->district, second_house->district);
}

static int material(House *first_house, House *second_house)
{
    return (int)first_house->material - (int)second_house->material;
}

static int year(House *first_house, House *second_house)
{
    return first_house->year - second_house->year;
}

static int lift(House *first_house, House *second_house)
{
    return first_house->lift - second_house->lift;
}

static int chute(House *first_house, House *second_house)
{
    return first_house->chute - second_house->chute;
}

static int flats(House *first_house, House *second_house)
{
    return first_house->flats - second_house->flats;
}

static int floors(House *first_house, House *second_house)
{
    return first_house->floors - second_house->floors;
}

static int area(House *first_house, House *second_house)
{
    return (first_house->area > second_house->area)
         - (first_house->area < second_house->area);
}


Comparator choose_compare(char *field)
{
    char *keys[] = {"developer", "district", "material", "year", "lift",
                    "chute", "flats", "floors", "area"};
    Comparator functions[] = {developer, district, material, year, lift,
                           chute, flats, floors, area};
    for (size_t field_index = 0; field_index < sizeof keys / sizeof *keys; ++field_index)
        if (strcmp(field, keys[field_index]) == 0)
            return functions[field_index];
    return NULL;
}
