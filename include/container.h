#pragma once

#include "struct_house.h"
#include <stddef.h>

typedef struct Block Block;
typedef struct Container Container;

typedef struct {
    size_t (*length)(Container *list);
    House *(*at)(Container *list, size_t index);
    House *(*first)(Container *list);
    House *(*last)(Container *list);
    House *(*next)(Container *list, House *item);
    House *(*previous)(Container *list, House *item);
    int (*insert)(Container *list, size_t index, House value);
    int (*push_front)(Container *list, House value);
    int (*push_back)(Container *list, House value);
    int (*erase)(Container *list, size_t index);
    int (*pop_front)(Container *list);
    int (*pop_back)(Container *list);
    int (*swap_items)(Container *list, size_t first_index, size_t second_index);
    int (*from_array)(Container *list, House *array, size_t house_count);
    int (*to_array)(Container *list, House **array);
    void (*clear)(Container *list);
} ContainerMethods;

struct Container {
    Block *first, *last;
    size_t size;
    ContainerMethods methods;
};

void init(Container *list);
size_t length(Container *list);
House *at(Container *list, size_t index);
House *first(Container *list);
House *last(Container *list);
House *next(Container *list, House *item);
House *previous(Container *list, House *item);
int insert(Container *list, size_t index, House value);
int push_front(Container *list, House value);
int push_back(Container *list, House value);
int erase(Container *list, size_t index);
int pop_front(Container *list);
int pop_back(Container *list);
int swap_items(Container *list, size_t first_index, size_t second_index);
int from_array(Container *list, House *array, size_t house_count);
int to_array(Container *list, House **array);
void clear(Container *list);
