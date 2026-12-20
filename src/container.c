#include "container.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

struct Block {
    Block *previous_block, *next_block;
    size_t used;
    House data[16];
};

void init(Container *list)
{
    *list = (Container){0};
    list->methods = (ContainerMethods){
        .length = length,
        .at = at,
        .first = first,
        .last = last,
        .next = next,
        .previous = previous,
        .insert = insert,
        .push_front = push_front,
        .push_back = push_back,
        .erase = erase,
        .pop_front = pop_front,
        .pop_back = pop_back,
        .swap_items = swap_items,
        .from_array = from_array,
        .to_array = to_array,
        .clear = clear
    };
}

size_t length(Container *list)
{
    return list->size;
}

static Block *locate(Container *list, size_t *index)
{
    Block *current_block = list->first;
    while (current_block && *index >= current_block->used) {
        *index -= current_block->used;
        current_block = current_block->next_block;
    }
    return current_block;
}

House *at(Container *list, size_t index)
{
    Block *current_block = locate(list, &index);
    return current_block ? &current_block->data[index] : NULL;
}

House *first(Container *list)
{
    return list->first ? list->first->data : NULL;
}

House *last(Container *list)
{
    Block *current_block = list->last;
    return current_block ? &current_block->data[current_block->used - 1] : NULL;
}

static House *neighbor(Container *list, House *item, bool forward)
{
    for (Block *current_block = list->first; current_block; current_block = current_block->next_block) {
        for (size_t position = 0; position < current_block->used; ++position) {
            if (&current_block->data[position] != item)
                continue;
            if (forward) {
                if (position + 1 < current_block->used)
                    return &current_block->data[position + 1];
                return current_block->next_block ? current_block->next_block->data : NULL;
            }
            if (position > 0)
                return &current_block->data[position - 1];
            Block *previous_block = current_block->previous_block;
            return previous_block ? &previous_block->data[previous_block->used - 1] : NULL;
        }
    }
    return NULL;
}

House *next(Container *list, House *item)
{
    return neighbor(list, item, true);
}

House *previous(Container *list, House *item)
{
    return neighbor(list, item, false);
}

int insert(Container *list, size_t index, House value)
{
    if (index > list->size) {
        fprintf(stderr, "Неверная позиция вставки.\n");
        return 1;
    }
    Block *current_block = list->last;
    if (index == list->size)
        index = current_block ? current_block->used : 0;
    else
        current_block = locate(list, &index);

    if (!current_block || current_block->used == sizeof current_block->data / sizeof *current_block->data) {
        Block *new_block = (Block *)malloc(sizeof *new_block);
        if (!new_block) {
            fprintf(stderr, "Нет памяти для блока.\n");
            return 1;
        }
        new_block->previous_block = current_block;
        new_block->next_block = current_block ? current_block->next_block : NULL;
        if (new_block->next_block)
            new_block->next_block->previous_block = new_block;
        else
            list->last = new_block;
        if (!current_block) {
            list->first = current_block = new_block;
            current_block->used = 0;
        } else {
            current_block->next_block = new_block;
            new_block->used = current_block->used / 2;
            current_block->used -= new_block->used;
            memcpy(new_block->data, current_block->data + current_block->used,
                   new_block->used * sizeof value);
            if (index >= current_block->used) {
                index -= current_block->used;
                current_block = new_block;
            }
        }
    }
    memmove(current_block->data + index + 1, current_block->data + index,
            (current_block->used - index) * sizeof value);
    current_block->data[index] = value;
    ++current_block->used;
    ++list->size;
    return 0;
}

int push_front(Container *list, House value) { return insert(list, 0, value); }
int push_back(Container *list, House value) { return insert(list, list->size, value); }

static void remove_block(Container *list, Block *current_block)
{
    if (current_block->previous_block)
        current_block->previous_block->next_block = current_block->next_block;
    else
        list->first = current_block->next_block;
    if (current_block->next_block)
        current_block->next_block->previous_block = current_block->previous_block;
    else
        list->last = current_block->previous_block;
    free(current_block);
}

int erase(Container *list, size_t index)
{
    Block *current_block = locate(list, &index);
    if (!current_block) {
        fprintf(stderr, "Нет элемента для удаления.\n");
        return 1;
    }
    --current_block->used;
    --list->size;
    memmove(current_block->data + index, current_block->data + index + 1,
            (current_block->used - index) * sizeof(House));
    if (!current_block->used)
        remove_block(list, current_block);
    return 0;
}

int pop_front(Container *list) { return erase(list, 0); }
int pop_back(Container *list) { return erase(list, list->size ? list->size - 1 : 0); }

int swap_items(Container *list, size_t first_index, size_t second_index)
{
    House *first_house = at(list, first_index), *second_house = at(list, second_index);
    if (!first_house || !second_house) {
        fprintf(stderr, "Неверный индекс при обмене.\n");
        return 1;
    }
    House temporary_house = *first_house;
    *first_house = *second_house;
    *second_house = temporary_house;
    return 0;
}

void clear(Container *list)
{
    while (list->first)
        remove_block(list, list->first);
    init(list);
}

int from_array(Container *list, House *array, size_t house_count)
{
    Container copy;
    init(&copy);
    for (size_t position = 0; position < house_count; ++position) {
        if (push_back(&copy, array[position])) {
            clear(&copy);
            return 1;
        }
    }
    clear(list);
    *list = copy;
    return 0;
}

int to_array(Container *list, House **array)
{
    *array = NULL;
    if (!list->size)
        return 0;
    if (list->size > SIZE_MAX / sizeof **array ||
        !(*array = (House *)malloc(list->size * sizeof **array))) {
        fprintf(stderr, "Нет памяти для массива.\n");
        return 1;
    }
    size_t offset = 0;
    for (Block *current_block = list->first; current_block; current_block = current_block->next_block) {
        memcpy(*array + offset, current_block->data, current_block->used * sizeof(House));
        offset += current_block->used;
    }
    return 0;
}
