#include "test.h"

int main()
{
    char *keys[] = {"year", "developer", "district", "material", "lift",
                    "chute", "flats", "floors", "area"};
    Container list;
    init(&list);
    CHECK(!shell_sort(&list, choose_compare("year"), false));
    CHECK(!patience_sort(&list, choose_compare("year"), true));
    for (int house_index = 0; house_index < 64; ++house_index) {
        House house = generate_house();
        CHECK(house.year >= 1000 && house.year <= 9999 && house.area > 0 && house.flats >= house.floors);
        CHECK(!push_back(&list, house));
    }
    for (int field_index = 0; field_index < 9; ++field_index) {
        Comparator compare = choose_compare(keys[field_index]);
        CHECK(compare != NULL);
        for (int direction = 0; direction < 2; ++direction) {
            CHECK(!shell_sort(&list, compare, direction));
            for (size_t position = 1; position < length(&list); ++position) {
                int sign = compare(at(&list, position - 1), at(&list, position));
                CHECK(direction ? sign >= 0 : sign <= 0);
            }
            CHECK(!patience_sort(&list, compare, !direction));
            for (size_t position = 1; position < length(&list); ++position) {
                int sign = compare(at(&list, position - 1), at(&list, position));
                CHECK(direction ? sign <= 0 : sign >= 0);
            }
        }
    }
    clear(&list);
    return 0;
}
