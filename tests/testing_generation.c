#include "test.h"

int main()
{
    FILE *stream = tmpfile();
    CHECK(stream && !generate_data(stream, 33));
    rewind(stream);
    Container list;
    init(&list);
    CHECK(!read_csv(stream, &list) && list.size == 33);
    for (size_t index = 0; index < list.size; ++index) {
        House *house = at(&list, index);
        CHECK(house->year >= 1000 && house->year <= 9999);
        CHECK(house->area > 0 && house->flats >= house->floors);
    }
    clear(&list);
    CHECK(!fclose(stream));
    return 0;
}
