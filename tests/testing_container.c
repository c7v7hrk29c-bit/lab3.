#include "test.h"

int main()
{
    Container list;
    init(&list);
    CHECK(list.methods.length(&list) == 0 && list.methods.at(&list, 0) == NULL);
    House house = generate_house();
    CHECK(length(&list) == 0 && !first(&list) && !last(&list));
    for (int house_index = 0; house_index < 80; ++house_index) {
        house.flats = house_index + 1;
        CHECK(!push_back(&list, house));
    }
    CHECK(length(&list) == 80 && !at(&list, 80));
    CHECK(!previous(&list, first(&list)) && !next(&list, last(&list)));
    for (size_t house_index = 1; house_index < 80; ++house_index) {
        CHECK(next(&list, at(&list, house_index - 1)) == at(&list, house_index));
        CHECK(previous(&list, at(&list, house_index)) == at(&list, house_index - 1));
    }
    CHECK(!push_front(&list, house) && first(&list)->flats == 80);
    CHECK(!pop_front(&list) && first(&list)->flats == 1);
    CHECK(!insert(&list, 23, house) && at(&list, 23)->flats == 80);
    CHECK(!erase(&list, 23) && at(&list, 23)->flats == 24);
    CHECK(!pop_back(&list) && last(&list)->flats == 79);
    CHECK(!swap_items(&list, 0, 78) && first(&list)->flats == 79 && last(&list)->flats == 1);
    House *copy;
    CHECK(!to_array(&list, &copy));
    CHECK(!from_array(&list, copy, 79));
    for (size_t house_index = 0; house_index < 79; ++house_index)
        CHECK(at(&list, house_index)->flats == copy[house_index].flats);
    free(copy);
    while (length(&list))
        CHECK(!erase(&list, length(&list) / 2));
    CHECK(!first(&list) && !last(&list));
    for (int house_index = 0; house_index < 50; ++house_index)
        CHECK(!push_back(&list, house));
    clear(&list);
    CHECK(!list.first && !list.last && !length(&list));
    clear(&list);
    CHECK(!list.methods.push_front(&list, house));
    CHECK(first(&list) == last(&list) && first(&list)->flats == house.flats);
    clear(&list);
    return 0;
}
