#include "test.h"

int main()
{
    House house = generate_house();
    Container list;
    init(&list);
    CHECK(!push_back(&list, house));
    FILE *stream = tmpfile();

    CHECK(stream && !print_table(stream, &list));
    rewind(stream);
    char *line;
    CHECK(!read_line(stream, &line) && line && strstr(line, "Площадь"));
    free(line);
    CHECK(!read_line(stream, &line) && line && strstr(line, house.lift ? "YES" : "NO"));
    free(line);
    CHECK(!read_line(stream, &line) && !line);
    CHECK(!fclose(stream));
    clear(&list);
    return 0;
}
