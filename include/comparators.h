#pragma once

#include "struct_house.h"

typedef int (*Comparator)(House *, House *);
Comparator choose_compare(char *field);
