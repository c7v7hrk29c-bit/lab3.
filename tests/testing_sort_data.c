#include "test.h"

int main()
{
    Container list, result;
    init(&list);
    init(&result);
    for (int year = 2000; year <= 2020; ++year) {
        House house = generate_house();
        house.year = year;
        CHECK(!push_back(&list, house));
    }
    Options options = {.patience = true, .descending = true, .compare = choose_compare("year")};
    FILE *stream = tmpfile();
    CHECK(stream && !sort_data(stream, &list, &options));
    rewind(stream);
    CHECK(!read_csv(stream, &result) && result.size == 21);
    for (size_t index = 0; index < result.size; ++index)
        CHECK(at(&result, index)->year == 2020 - (int)index);
    clear(&result);
    clear(&list);
    CHECK(!fclose(stream));
    return 0;
}
