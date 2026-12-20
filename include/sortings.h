#pragma once

#include "container.h"
#include "comparators.h"

int shell_sort(Container *list, Comparator compare, bool descending);
int patience_sort(Container *list, Comparator compare, bool descending);
