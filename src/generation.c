#include "generation.h"
#include "csv.h"
#include <stdlib.h>
#include <string.h>

House generate_house()
{
    char *developers[] = {"Маяк", "СтройДом", "Горизонт", "СеверСтрой", "Квартал"};
    char *districts[] = {"Парковый", "Сосновый бор", "Северный", "Заречье", "Центр"};
    int levels[] = {3, 5, 9, 12, 16, 17, 22, 25};
    House house = {0};
    strcpy(house.developer, developers[rand() % 5]);
    strcpy(house.district, districts[rand() % 5]);
    house.floors = levels[rand() % 8];
    house.material = house.floors > 17 ? MONOLITH : rand() % 3;
    house.year = (house.material == MONOLITH ? 2000 : 1970) + rand() % 26;
    house.lift = house.floors > 5;
    house.chute = house.lift && rand() % 2;
    house.flats = house.floors * (1 + rand() % 5) * (3 + rand() % 4);
    house.area = (3000 + rand() % 8001) / 100.0;
    return house;
}

int generate_data(FILE *output_stream, size_t house_count)
{
    for (size_t house_index = 0; house_index < house_count; ++house_index) {
        House house = generate_house();
        if (write_csv(output_stream, &house))
            return 1;
    }
    return 0;
}
