#include "fit.h"
#include <stdio.h>

int main(void) {
    fit_file_t* file = fit_open("tests/activity.fit");
    if (!file) {
        perror("fit_open");
        printf("Opening Failed\n");
    } else {
        printf("Opening Succeeded\n");
    }

    fit_error_t ret = fit_parse(file);
    if (ret != FIT_OK)
        printf("Parsing Failed\n");
    else
        printf("Parsing Succeeded\n");

    printf("%zu\n", fit_record_count(file));
    for (size_t i = 0; i < fit_record_count(file); ++i) {
        const fit_record_t* record = fit_get_record(file, i);
        
        if (record->valid_fields & FIT_RECORD_TIMESTAMP)
            printf("%u\n", record->timestamp);
    }

    fit_close(file);
}
