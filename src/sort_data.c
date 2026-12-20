#include "sort_data.h"
#include "csv.h"
#include "sortings.h"

int sort_data(FILE *output_stream, Container *list, Options *options)
{
    int error;
    if (options->patience)
        error = patience_sort(list, options->compare, options->descending);
    else
        error = shell_sort(list, options->compare, options->descending);
    if (error)
        return 1;

    for (size_t index = 0; index < list->methods.length(list); ++index) {
        if (write_csv(output_stream, list->methods.at(list, index)))
            return 1;
    }
    return 0;
}
