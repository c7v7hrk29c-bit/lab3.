#include "sortings.h"
#include <stdio.h>
#include <stdlib.h>

static bool before(Container *list, size_t current_index, size_t comparison_index,
                   Comparator compare, bool descending)
{
    int order = compare(list->methods.at(list, current_index), list->methods.at(list, comparison_index));
    return descending ? order > 0 : order < 0;
}

int shell_sort(Container *list, Comparator compare, bool descending)
{
    size_t house_count = list->methods.length(list);
    for (size_t gap = house_count / 2; gap > 0; gap /= 2) {
        for (size_t current_index = gap; current_index < house_count; ++current_index) {
            size_t comparison_index = current_index;
            while (comparison_index >= gap &&
                   before(list, comparison_index, comparison_index - gap, compare, descending)) {
                if (list->methods.swap_items(list, comparison_index, comparison_index - gap))
                    return 1;
                comparison_index -= gap;
            }
        }
    }
    return 0;
}

static int move_left(Container *list, size_t source_index, size_t target_index)
{
    while (source_index > target_index) {
        if (list->methods.swap_items(list, source_index, source_index - 1))
            return 1;
        --source_index;
    }
    return 0;
}

int patience_sort(Container *list, Comparator compare, bool descending)
{
    size_t house_count = list->methods.length(list);
    if (house_count < 2)
        return 0;
    size_t *pile_sizes = (size_t *)calloc(house_count, sizeof *pile_sizes);
    if (!pile_sizes) {
        fprintf(stderr, "Нет памяти для размеров стопок.\n");
        return 1;
    }
    size_t pile_count = 0;
    for (size_t current_index = 0; current_index < house_count; ++current_index) {
        size_t pile_index = 0, top_index = 0;
        while (pile_index < pile_count &&
               before(list, top_index, current_index, compare, descending)) {
            top_index += pile_sizes[pile_index];
            ++pile_index;
        }
        if (pile_index == pile_count)
            ++pile_count;
        if (move_left(list, current_index, top_index)) {
            free(pile_sizes);
            return 1;
        }
        ++pile_sizes[pile_index];
    }
    for (size_t current_index = 0; current_index < house_count; ++current_index) {
        size_t best_index = house_count, selected_pile = 0, top_index = current_index;
        for (size_t pile_index = 0; pile_index < pile_count; ++pile_index) {
            if (pile_sizes[pile_index] &&
                (best_index == house_count ||
                 before(list, top_index, best_index, compare, descending))) {
                best_index = top_index;
                selected_pile = pile_index;
            }
            top_index += pile_sizes[pile_index];
        }
        if (move_left(list, best_index, current_index)) {
            free(pile_sizes);
            return 1;
        }
        --pile_sizes[selected_pile];
    }
    free(pile_sizes);
    return 0;
}
