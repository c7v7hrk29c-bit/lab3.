#include "print_table.h"

static void cell(FILE *output_stream, char *text, int width)
{
    while (*text && width > 0) {
        do {
            fputc(*text++, output_stream);
        } while (((unsigned char)*text & 0xc0) == 0x80);
        --width;
    }
    while (width-- > 0)
        fputc(' ', output_stream);
    fputs(" | ", output_stream);
}

int print_table(FILE *output_stream, Container *list)
{
    cell(output_stream, "Застройщик", 24);
    cell(output_stream, "Микрорайон", 22);
    cell(output_stream, "Тип", 10);
    fprintf(output_stream, "Год  | Лифт | Мусоропровод |   Квартиры |      Этажи |    Площадь\n");
    for (size_t field_index = 0; field_index < length(list); ++field_index) {
        House *house = at(list, field_index);
        cell(output_stream, house->developer, 24);
        cell(output_stream, house->district, 22);
        cell(output_stream, material_name(house->material), 10);
        if (house->area >= 9999999.995) {
            fprintf(stderr, "Площадь не помещается в столбец таблицы.\n");
            return 1;
        }
        fprintf(output_stream, "%4d | %-4s | %-12s | %10d | %10d | %10.2f\n",
                house->year, house->lift ? "YES" : "NO", house->chute ? "YES" : "NO",
                house->flats, house->floors, house->area);
    }
    if (ferror(output_stream)) {
        fprintf(stderr, "Ошибка записи таблицы.\n");
        return 1;
    }
    return 0;
}
