#include "test.h"

int main()
{
    CHECK(!strcmp(material_name(PANEL), "панельный"));
    CHECK(!strcmp(material_name(BRICK), "кирпичный"));
    CHECK(!strcmp(material_name(MONOLITH), "монолитный"));
    return 0;
}
