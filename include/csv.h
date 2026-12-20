#pragma once

#include "container.h"
#include <stdio.h>

int read_line(FILE *input_stream, char **line);
int read_csv(FILE *input_stream, Container *list);
int write_csv(FILE *output_stream, House *house);
