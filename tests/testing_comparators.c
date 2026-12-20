#include "test.h"

int main()
{
    House first_house = {.year = 1985, .area = 52.75};
    House second_house = {.year = 1990, .area = 52.50};
    CHECK(choose_compare("year")(&first_house, &second_house) < 0);
    CHECK(choose_compare("area")(&first_house, &second_house) > 0);
    CHECK(choose_compare("year")(&first_house, &first_house) == 0);
    CHECK(!choose_compare("unknown"));
    return 0;
}
