#pragma once

#include "struct_house.h"
#include <stdio.h>

House generate_house();
int generate_data(FILE *output_stream, size_t house_count);
