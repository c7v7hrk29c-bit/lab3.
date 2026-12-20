#include "test.h"

int main()
{
    House house = generate_house();
    strcpy(house.developer, "Дом, \"Юг\"");
    house.area = 59.125;
    CHECK(!strcmp(material_name(BRICK), "кирпичный"));
    FILE *stream = tmpfile();
    CHECK(stream && !write_csv(stream, &house));
    rewind(stream);
    Container list;
    init(&list);
    CHECK(!read_csv(stream, &list) && length(&list) == 1);
    CHECK(!strcmp(first(&list)->developer, house.developer) && first(&list)->area == house.area);
    CHECK(!fclose(stream));
    clear(&list);
    return 0;
}
