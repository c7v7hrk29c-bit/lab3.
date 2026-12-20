#include "header.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    srand(15);
    Comparator compare = choose_compare("year");
    if (fprintf(stdout, "n,run,shell_ms,patience_ms\n") < 0) {
        fprintf(stderr, "Ошибка записи заголовка.\n");
        return 1;
    }
    for (int house_count = 64; house_count <= 640; house_count += 64) {
        for (int run = 1; run <= 15; ++run) {
            Container shell_list, patience_list;
            init(&shell_list);
            init(&patience_list);
            for (int house_index = 0; house_index < house_count; ++house_index) {
                House house = generate_house();
                if (push_back(&shell_list, house) || push_back(&patience_list, house)) {
                    clear(&shell_list);
                    clear(&patience_list);
                    return 1;
                }
            }
            clock_t start = clock();
            int error = shell_sort(&shell_list, compare, false);
            clock_t middle = clock();
            error = error || patience_sort(&patience_list, compare, false);
            clock_t end = clock();
            clear(&shell_list);
            clear(&patience_list);
            if (error)
                return 1;
            if (start == (clock_t)-1 || middle <= start || end <= middle ||
                fprintf(stdout, "%d,%d,%.9f,%.9f\n", house_count, run,
                        1000.0 * (middle - start) / CLOCKS_PER_SEC,
                        1000.0 * (end - middle) / CLOCKS_PER_SEC) < 0 ||
                fflush(stdout)) {
                fprintf(stderr, "Ошибка таймера или записи измерений.\n");
                return 1;
            }
        }
    }
    return 0;
}
