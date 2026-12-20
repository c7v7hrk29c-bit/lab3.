#include "test.h"

int main()
{
    char *arguments[] = {"houses", "--sort", "-t", "D", "--in=x", "-a", "patience"};
    Options options;
    CHECK(!parse_arguments(7, arguments, &options) && options.mode == SORT && options.descending &&
          options.patience && !strcmp(options.input, "x"));
    char *generate[] = {"houses", "-g", "12"};
    CHECK(!parse_arguments(3, generate, &options) && options.number == 12);
    char *print[] = {"houses", "-P"};
    CHECK(!parse_arguments(2, print, &options) && options.mode == PRINT);
    return 0;
}
